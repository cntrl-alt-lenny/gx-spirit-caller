; func_ov004_021f7f0c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c2c
        .extern func_0209e4f8
        .extern func_ov004_021ff92c
        .global func_ov004_021f7f0c
        .arm
func_ov004_021f7f0c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
.L_1c:
    bl func_0209e4f8
    cmp r0, #0x8000
    bne .L_1c
    ldr r0, _LIT0
    bl func_ov004_021ff92c
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c2c
