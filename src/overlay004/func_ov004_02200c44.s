; func_ov004_02200c44 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293cec
        .extern func_ov004_021fe9cc
        .extern func_ov004_021ff92c
        .extern func_ov004_022002a0
        .global func_ov004_02200c44
        .arm
func_ov004_02200c44:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r4, _LIT0
    mov r5, #0x0
.L_10:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x6
    ldr r0, [r0, #0x8]
    bl func_ov004_022002a0
    ldr r0, [r4]
    ldr r0, [r0, r5, lsl #0x6]
    bl func_ov004_021fe9cc
    add r5, r5, #0x1
    cmp r5, #0x2
    blt .L_10
    ldr r0, _LIT0
    bl func_ov004_021ff92c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293cec
