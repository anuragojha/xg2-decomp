# port/src/stack64.S (Linux build; Windows: stack64.asm): run a function on a stack of our own (the fixed-address
# game-thread stacks, port/src/ultra.cpp RunOnFixedStack).
# void xg2_call_on_stack(void *arg, void (*fn)(void *), void *sp): fn never returns.
# System V: arg in rdi (left there for fn), fn in rsi, sp in rdx.
    .text
    .globl xg2_call_on_stack
    .type xg2_call_on_stack, @function
xg2_call_on_stack:
    mov %rdx, %rsp
    and $-16, %rsp      # 16-byte aligned at the call, as the ABI wants
    xor %ebp, %ebp      # (the end of the frame chain for debuggers)
    call *%rsi
    ud2
    .size xg2_call_on_stack, . - xg2_call_on_stack
    .section .note.GNU-stack, "", @progbits
