; port/src/stack64.asm (64-bit build only): run a function on a stack of our own (test mode's fixed-address
; game-thread stacks, port/src/ultra.cpp RunOnFixedStack). x64 MSVC has no inline assembly.
.code
; void xg2_call_on_stack(void *arg, void (*fn)(void *), void *sp): sp 16-byte aligned; fn never returns
xg2_call_on_stack PROC
    mov rsp, r8
    sub rsp, 32         ; the callee's shadow space; rsp stays 16-byte aligned for the call
    call rdx
    int 3
xg2_call_on_stack ENDP
END
