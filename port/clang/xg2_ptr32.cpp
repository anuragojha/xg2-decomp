// port/clang/xg2_ptr32.cpp: a clang plugin for the Linux build (built and loaded by port/CMakeLists.txt).
//
// The game keeps its pointers in 4 bytes (P32: __ptr32 __uptr, docs/PORT_64BIT.md), which clang compiles as pointers in
// LLVM address space 271 (270: sign-extended __sptr). Clang's x86 code generator handles loads, stores and plain
// conversions of such pointers, but not everything its optimiser makes of them (LLVM 20):
//   - a copy or fill through one (a struct assignment, or a loop the optimiser turned into memcpy / memset) that
//     becomes a call to the C library: "cannot lower memory intrinsic in address space 271"
//   - a conversion between the two pointer sizes inside a constant table (a switch turned into a table of addresses):
//     "Unsupported expression in static initializer: addrspacecast"
//   - the same conversion on a vector of pointers (stores the optimiser combined): "Do not know how to split this
//     operator's operand"
//   - a call straight through a 4-byte function pointer (port code without PC_FN)
// This pass runs last in the optimiser and rewrites each of these into what the code generator does handle, with the
// same meaning: a conversion between the sizes becomes integer arithmetic (zero- or sign-extension, truncation), and
// copies, fills and calls get 8-byte pointers. Nothing else changes.
//
// A second pass, first in the optimiser, is about alignment. The x86-64 System V ABI (Linux) gives every global
// array of 16 bytes or more 16-byte alignment, and clang assumes it of arrays it only sees declared, too, so it
// copied them with aligned SSE instructions (movaps). The game's data isn't laid out by this compiler: it sits
// where the N64 put it (port/gen_data.py keeps each N64 address's place in a 4 KB page), aligned only as its type
// needs, and an aligned copy to D_8017CA08 (at ...A08) crashed the first Linux run (func_8005566C). Windows' ABI
// has no such rule. So: declared arrays get their element type's alignment back, and loads, stores and copies
// that clang had already given the larger alignment through them get the smaller one.
//
// A third, also first, is about small parameters (s8, u8, s16, u16). The System V ABI has the caller widen such an
// argument to 32 bits and clang's functions trust that it was done to their own parameter's type. The game's files
// each declare the functions they call themselves, and not always as the function is defined (an s32 passed where
// the function has a u16): the N64's functions cut every small parameter to their own type on entry, and so do
// Windows builds (there the convention leaves it to the function), but here the function would use the caller's
// 32 bits whole. So the game's functions lose the marks (signext, zeroext) that say their parameters arrive
// widened, and widen them themselves. tools/argwidth.py lists what this doesn't cover.
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/InstIterator.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/IR/Module.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Passes/PassPlugin.h"

using namespace llvm;

namespace {

// x86's 32-bit pointer address spaces: 270 sign-extends to 64 bits, 271 zero-extends
bool Is32(unsigned as) {
    return as == 270 || as == 271;
}
bool Is32(Type* t) {
    t = t->getScalarType();
    return t->isPointerTy() && Is32(t->getPointerAddressSpace());
}
// a conversion between a 32-bit and a 64-bit (address space 0) pointer
bool IsSizeCast(unsigned from, unsigned to) {
    return (Is32(from) && to == 0) || (from == 0 && Is32(to));
}

// the conversion as integers: 64 -> 32 truncates; 32 -> 64 extends with zeros (271) or the sign (270)
Value* CastAsInts(IRBuilder<>& b, Value* v, Type* to) {
    Type* from = v->getType();
    const unsigned fromAs = from->getScalarType()->getPointerAddressSpace();
    auto intOf = [&](Type* t, unsigned bits) -> Type* {
        Type* i = b.getIntNTy(bits);
        if (auto* vt = dyn_cast<VectorType>(t)) return VectorType::get(i, vt->getElementCount());
        return i;
    };
    const unsigned fromBits = Is32(fromAs) ? 32 : 64, toBits = fromBits == 32 ? 64 : 32;
    Value* n = b.CreatePtrToInt(v, intOf(from, fromBits));
    n = toBits < fromBits ? b.CreateTrunc(n, intOf(to, toBits))
        : fromAs == 270  ? b.CreateSExt(n, intOf(to, toBits))
                         : b.CreateZExt(n, intOf(to, toBits));
    return b.CreateIntToPtr(n, to);
}

// the same for constants (tables, stored addresses): ptrtoint, trunc and inttoptr are constant expressions the
// code generator can emit (a 4-byte relocation); the extension of a 4-byte constant pointer is folded first
Constant* FixConstant(Constant* c, DenseMap<Constant*, Constant*>& done) {
    if (isa<GlobalValue>(c)) return c;  // (its operands are its initialiser, not part of this constant)
    if (auto it = done.find(c); it != done.end()) return it->second;
    Constant* out = c;
    if (auto* ce = dyn_cast<ConstantExpr>(c)) {
        SmallVector<Constant*, 4> ops;
        bool changed = false;
        for (Value* op : ce->operands()) {
            Constant* f = FixConstant(cast<Constant>(op), done);
            changed |= f != op;
            ops.push_back(f);
        }
        if (ce->getOpcode() == Instruction::AddrSpaceCast &&
            IsSizeCast(ce->getOperand(0)->getType()->getScalarType()->getPointerAddressSpace(),
                       ce->getType()->getScalarType()->getPointerAddressSpace()) &&
            !ce->getType()->isVectorTy() && ce->getOperand(0)->getType()->getPointerAddressSpace() == 0) {
            Type* i64 = Type::getInt64Ty(c->getContext());
            Type* i32 = Type::getInt32Ty(c->getContext());
            out = ConstantExpr::getIntToPtr(ConstantExpr::getTrunc(ConstantExpr::getPtrToInt(ops[0], i64), i32),
                                            ce->getType());
        } else if (changed) {
            out = ce->getWithOperands(ops);
        }
    } else if (isa<ConstantAggregate>(c)) {
        SmallVector<Constant*, 8> ops;
        bool changed = false;
        for (Value* op : c->operands()) {
            Constant* f = FixConstant(cast<Constant>(op), done);
            changed |= f != op;
            ops.push_back(f);
        }
        if (changed) {
            if (auto* a = dyn_cast<ConstantArray>(c)) out = ConstantArray::get(a->getType(), ops);
            else if (auto* s = dyn_cast<ConstantStruct>(c)) out = ConstantStruct::get(s->getType(), ops);
            else out = ConstantVector::get(ops);
        }
    }
    done[c] = out;
    return out;
}
bool HasSizeCast(Constant* c, DenseMap<Constant*, bool>& seen) {
    if (isa<GlobalValue>(c)) return false;
    if (auto it = seen.find(c); it != seen.end()) return it->second;
    bool r = false;
    if (auto* ce = dyn_cast<ConstantExpr>(c); ce && ce->getOpcode() == Instruction::AddrSpaceCast &&
        IsSizeCast(ce->getOperand(0)->getType()->getScalarType()->getPointerAddressSpace(),
                   ce->getType()->getScalarType()->getPointerAddressSpace()))
        r = true;
    for (Value* op : c->operands())
        if (!r && isa<Constant>(op)) r = HasSizeCast(cast<Constant>(op), seen);
    seen[c] = r;
    return r;
}

// an 8-byte pointer for v (a 4-byte one converted; others as they are)
Value* To64(IRBuilder<>& b, Value* v) {
    return Is32(v->getType()) ? CastAsInts(b, v, b.getPtrTy(0)) : v;
}

bool FixFunction(Function& f, DenseMap<Constant*, Constant*>& done, DenseMap<Constant*, bool>& seen) {
    bool changed = false;
    SmallVector<Instruction*, 16> work;
    for (Instruction& i : instructions(f)) work.push_back(&i);
    for (Instruction* i : work) {
        // constant operands holding a size conversion (an address stored as 4 bytes, a vector of them)
        for (unsigned k = 0; k < i->getNumOperands(); k++) {
            auto* c = dyn_cast<Constant>(i->getOperand(k));
            if (!c || isa<GlobalValue>(c) || !HasSizeCast(c, seen)) continue;
            if (isa<PHINode>(i)) {  // (a phi's operands can't be instructions here; constants are fine as they are)
                Constant* fixed = FixConstant(c, done);
                if (fixed != c) i->setOperand(k, fixed), changed = true;
                continue;
            }
            if (auto* ce = dyn_cast<ConstantExpr>(c); ce && ce->getOpcode() == Instruction::AddrSpaceCast &&
                                                       ce->getType()->isVectorTy()) {
                IRBuilder<> b(i);
                i->setOperand(k, CastAsInts(b, FixConstant(ce->getOperand(0), done), ce->getType()));
                changed = true;
                continue;
            }
            Constant* fixed = FixConstant(c, done);
            if (fixed != c) i->setOperand(k, fixed), changed = true;
        }
        IRBuilder<> b(i);
        if (auto* asc = dyn_cast<AddrSpaceCastInst>(i)) {  // a size conversion: as integers
            if (IsSizeCast(asc->getSrcAddressSpace(), asc->getDestAddressSpace())) {
                Value* v = CastAsInts(b, asc->getPointerOperand(), asc->getType());
                v->takeName(asc);
                asc->replaceAllUsesWith(v);
                asc->eraseFromParent();
                changed = true;
            }
        } else if (auto* mi = dyn_cast<MemIntrinsic>(i)) {  // copies and fills: on 8-byte pointers
            Value* src = isa<MemTransferInst>(mi) ? cast<MemTransferInst>(mi)->getRawSource() : nullptr;
            if (!Is32(mi->getRawDest()->getType()) && !(src && Is32(src->getType()))) continue;
            Value* dst = To64(b, mi->getRawDest());
            Instruction* repl = nullptr;
            if (auto* ms = dyn_cast<MemSetInst>(mi)) {
                repl = isa<MemSetInlineInst>(ms)
                           ? b.CreateMemSetInline(dst, ms->getDestAlign(), ms->getValue(), ms->getLength(), ms->isVolatile())
                           : b.CreateMemSet(dst, ms->getValue(), ms->getLength(), ms->getDestAlign(), ms->isVolatile());
            } else if (auto* mc = dyn_cast<MemCpyInst>(mi)) {
                repl = isa<MemCpyInlineInst>(mc)
                           ? b.CreateMemCpyInline(dst, mc->getDestAlign(), To64(b, src), mc->getSourceAlign(),
                                                  mc->getLength(), mc->isVolatile())
                           : b.CreateMemCpy(dst, mc->getDestAlign(), To64(b, src), mc->getSourceAlign(), mc->getLength(),
                                            mc->isVolatile());
            } else if (auto* mm = dyn_cast<MemMoveInst>(mi)) {
                repl = b.CreateMemMove(dst, mm->getDestAlign(), To64(b, src), mm->getSourceAlign(), mm->getLength(),
                                       mm->isVolatile());
            }
            if (repl) {
                repl->copyMetadata(*mi);
                mi->eraseFromParent();
                changed = true;
            }
        } else if (auto* call = dyn_cast<CallBase>(i)) {  // a call through a 4-byte function pointer
            if (!call->getCalledFunction() && !call->isInlineAsm() && Is32(call->getCalledOperand()->getType())) {
                call->setCalledOperand(To64(b, call->getCalledOperand()));
                changed = true;
            }
        }
    }
    return changed;
}

struct Ptr32Pass : PassInfoMixin<Ptr32Pass> {
    PreservedAnalyses run(Module& m, ModuleAnalysisManager&) {
        DenseMap<Constant*, Constant*> done;
        DenseMap<Constant*, bool> seen;
        bool changed = false;
        for (GlobalVariable& g : m.globals()) {
            if (!g.hasInitializer() || !HasSizeCast(g.getInitializer(), seen)) continue;
            g.setInitializer(FixConstant(g.getInitializer(), done));
            changed = true;
        }
        for (Function& f : m)
            if (!f.isDeclaration()) changed |= FixFunction(f, done, seen);
        return changed ? PreservedAnalyses::none() : PreservedAnalyses::all();
    }
};

// declared arrays: no alignment beyond their element type's (the ABI's large-array rule undone; see the top)
struct ArrayAlignPass : PassInfoMixin<ArrayAlignPass> {
    PreservedAnalyses run(Module& m, ModuleAnalysisManager&) {
        const DataLayout& dl = m.getDataLayout();
        DenseMap<const Value*, Align> lowered;
        for (GlobalVariable& g : m.globals()) {
            auto* at = dyn_cast<ArrayType>(g.getValueType());
            if (!g.isDeclaration() || !at) continue;
            const Align own = dl.getABITypeAlign(at->getElementType());
            if (g.getAlign() && *g.getAlign() > own) {
                g.setAlignment(own);
                lowered[&g] = own;
            }
        }
        if (lowered.empty()) return PreservedAnalyses::all();
        // an access at offset o into an object aligned to A is aligned to min(A, o's lowest set bit); clang worked it
        // out with 16 for A, so the smaller of its answer and the object's real alignment is the right one
        // (through selects and phis too: `(c ? D_a : D_b)[0]`)
        auto limit = [&](const Value* ptr) -> std::optional<Align> {
            SmallVector<const Value*, 4> objs;
            getUnderlyingObjects(ptr, objs);
            std::optional<Align> r;
            for (const Value* o : objs)
                if (auto it = lowered.find(o); it != lowered.end()) r = r ? std::min(*r, it->second) : it->second;
            return r;
        };
        for (Function& f : m) {
            for (Instruction& i : instructions(f)) {
                if (auto* ld = dyn_cast<LoadInst>(&i)) {
                    if (auto a = limit(ld->getPointerOperand())) ld->setAlignment(std::min(ld->getAlign(), *a));
                } else if (auto* st = dyn_cast<StoreInst>(&i)) {
                    if (auto a = limit(st->getPointerOperand())) st->setAlignment(std::min(st->getAlign(), *a));
                } else if (auto* rmw = dyn_cast<AtomicRMWInst>(&i)) {
                    if (auto a = limit(rmw->getPointerOperand())) rmw->setAlignment(std::min(rmw->getAlign(), *a));
                } else if (auto* cx = dyn_cast<AtomicCmpXchgInst>(&i)) {
                    if (auto a = limit(cx->getPointerOperand())) cx->setAlignment(std::min(cx->getAlign(), *a));
                } else if (auto* mi = dyn_cast<MemIntrinsic>(&i)) {
                    if (auto a = limit(mi->getRawDest())) mi->setDestAlignment(std::min(mi->getDestAlign().valueOrOne(), *a));
                    if (auto* mt = dyn_cast<MemTransferInst>(mi))
                        if (auto a = limit(mt->getRawSource()))
                            mt->setSourceAlignment(std::min(mt->getSourceAlign().valueOrOne(), *a));
                }
            }
        }
        return PreservedAnalyses::none();
    }
};

// a function widens its own small parameters (see the top)
struct OwnWideningPass : PassInfoMixin<OwnWideningPass> {
    PreservedAnalyses run(Module& m, ModuleAnalysisManager&) {
        bool changed = false;
        for (Function& f : m) {
            if (f.isDeclaration()) continue;
            for (Argument& a : f.args()) {
                for (Attribute::AttrKind k : { Attribute::SExt, Attribute::ZExt }) {
                    if (!a.hasAttribute(k)) continue;
                    a.removeAttr(k);
                    changed = true;
                }
            }
        }
        return changed ? PreservedAnalyses::none() : PreservedAnalyses::all();
    }
};

}  // namespace

extern "C" LLVM_ATTRIBUTE_WEAK PassPluginLibraryInfo llvmGetPassPluginInfo() {
    return { LLVM_PLUGIN_API_VERSION, "xg2-ptr32", "1", [](PassBuilder& pb) {
                pb.registerPipelineStartEPCallback(
                    [](ModulePassManager& mpm, OptimizationLevel) {
                        mpm.addPass(ArrayAlignPass());
                        mpm.addPass(OwnWideningPass());
                    });
                pb.registerOptimizerLastEPCallback(
                    [](ModulePassManager& mpm, OptimizationLevel, ThinOrFullLTOPhase) { mpm.addPass(Ptr32Pass()); });
            } };
}
