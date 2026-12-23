; func_ov004_021f3a44 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e36b0
        .extern func_ov004_021e7958
        .extern func_ov004_021f3a1c
        .extern func_ov004_021f8b84
        .extern func_ov004_021f8be8
        .global func_ov004_021f3a44
        .arm
func_ov004_021f3a44:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e36b0
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021f8b84
    mov r0, #0x7
    bl func_ov004_021f8be8
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f3a1c
