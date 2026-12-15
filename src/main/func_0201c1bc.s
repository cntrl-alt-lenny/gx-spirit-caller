; func_0201c1bc — whole-function ship-as-.s (GLOBAL_ASM endgame, brief 302):
; the original disassembly emitted verbatim as a byte-exact mwasm TU.
; For reg-alloc-walled functions with no C match (brief 294 endgame).

        .text
        .extern func_ov000_021b3004
        .extern GetSystemWork
        .extern func_02018fbc
        .global func_0201c1bc
        .arm
func_0201c1bc:
    stmdb sp!, {r4, lr}
    bl GetSystemWork
    mov r4, r0
    ldr r0, [r4, #0x818]
    bl func_ov000_021b3004
    str r0, [r4, #0x810]
    mov r0, #0x1
    bl func_02018fbc
    ldmia sp!, {r4, pc}
