; func_ov004_021ff1bc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a24
        .extern func_ov004_021fdad8
        .extern func_ov004_021fe76c
        .extern func_ov004_021ff6cc
        .global func_ov004_021ff1bc
        .arm
func_ov004_021ff1bc:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r4, _LIT0
    mov r5, #0x0
.L_10:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x78c]
    bl func_ov004_021fdad8
    add r5, r5, #0x1
    cmp r5, #0x2
    blt .L_10
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x788]
    bl func_ov004_021fe76c
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293a24
