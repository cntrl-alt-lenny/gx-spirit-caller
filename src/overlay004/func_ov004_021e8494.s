; func_ov004_021e8494 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_02093bfc
        .extern func_ov004_021df130
        .extern func_ov004_021f83c0
        .global func_ov004_021e8494
        .arm
func_ov004_021e8494:
    stmdb sp!, {lr}
    sub sp, sp, #0xec
    add r0, sp, #0x0
    bl func_ov004_021df130
    cmp r0, #0x1
    beq .L_1c
    bl func_02093bfc
.L_1c:
    add r0, sp, #0x0
    bl func_ov004_021f83c0
    add sp, sp, #0xec
    ldmia sp!, {pc}
