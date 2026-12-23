; func_ov004_022009e4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a8c
        .extern func_ov004_021fe76c
        .extern func_ov004_021ff6cc
        .extern func_ov004_02200040
        .global func_ov004_022009e4
        .arm
func_ov004_022009e4:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r4, _LIT0
    mov r5, #0x0
.L_10:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x6
    ldr r0, [r0, #0x8]
    bl func_ov004_02200040
    ldr r0, [r4]
    ldr r0, [r0, r5, lsl #0x6]
    bl func_ov004_021fe76c
    add r5, r5, #0x1
    cmp r5, #0x2
    blt .L_10
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293a8c
