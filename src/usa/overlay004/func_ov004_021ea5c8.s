; func_ov004_021ea5c8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e349c
        .extern func_ov004_021e7744
        .extern func_ov004_021ea5a0
        .extern func_ov004_021f8988
        .global func_ov004_021ea5c8
        .arm
func_ov004_021ea5c8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e349c
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x6
    bl func_ov004_021f8988
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021ea5a0
