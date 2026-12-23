; func_ov004_021f5fe0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e7958
        .extern func_ov004_021f5fb0
        .extern func_ov004_021fec44
        .extern func_ov004_021ff890
        .global func_ov004_021f5fe0
        .arm
func_ov004_021f5fe0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x2
    mov r1, #0x0
    mov r2, #0x15
    mov r3, #0x8
    bl func_ov004_021fec44
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff890
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f5fb0
