; func_ov004_021e39a4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938b0
        .extern func_ov004_021fe224
        .global func_ov004_021e39a4
        .arm
func_ov004_021e39a4:
    stmdb sp!, {r4, r5, r6, lr}
    mov r6, #0x0
    ldr r4, _LIT0
    mov r5, r6
.L_10:
    ldr r0, [r4]
    ldr r0, [r0, r6, lsl #0x2]
    cmp r0, #0x0
    beq .L_2c
    bl func_ov004_021fe224
    ldr r0, [r4]
    str r5, [r0, r6, lsl #0x2]
.L_2c:
    add r6, r6, #0x1
    cmp r6, #0x4
    blt .L_10
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_022938b0
