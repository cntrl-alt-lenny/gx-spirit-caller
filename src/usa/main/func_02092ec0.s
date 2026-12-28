; OSi_DisplayExContext — whole-function ship-as-.s (GLOBAL_ASM endgame, brief 302):
; the original disassembly emitted verbatim as a byte-exact mwasm TU.
; For reg-alloc-walled functions with no C match (brief 294 endgame).

        .text
        .extern gOsiExceptionUserHandler
        .extern gOsiExceptionUserHandlerArg
        .extern gOsiExceptionContext
        .extern OS_EnableProtectionUnit
        .extern OS_DisableProtectionUnit
        .global OSi_DisplayExContext
        .arm
OSi_DisplayExContext:
    stmfd sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqfd sp!, {lr}
    bxeq lr
    mov r0, sp
    ldr r1, _LIT1
    msr CPSR_fsxc, r1
    mov sp, r0
    bl OS_EnableProtectionUnit
    ldr r1, _LIT2
    ldr r0, _LIT0
    ldr r1, [r1]
    ldr r2, [r0]
    ldr r0, _LIT3
    blx r2
    bl OS_DisableProtectionUnit
    add sp, sp, #0x4
    ldmfd sp!, {lr}
    bx lr
_LIT0: .word gOsiExceptionUserHandler
_LIT1: .word 0x0000009f
_LIT2: .word gOsiExceptionUserHandlerArg
_LIT3: .word gOsiExceptionContext
