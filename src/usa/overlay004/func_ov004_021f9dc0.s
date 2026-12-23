; func_ov004_021f9dc0 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02209714
        .extern data_ov004_022939e4
        .extern func_ov004_021fe224
        .extern func_ov004_021ff0b4
        .extern func_ov004_021ff6cc
        .extern func_ov004_0220084c
        .global func_ov004_021f9dc0
        .arm
func_ov004_021f9dc0:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0x4
    mov r3, #0x4000000
    ldr r2, [r3]
    ldr r1, _LIT0
    bic r2, r2, #0xe000
    str r2, [r3]
    ldr r1, [r1]
    mov r6, r0
    ldr r0, [r1]
    bl func_ov004_021fe224
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x4]
    bl func_ov004_021fe224
    ldr r7, _LIT0
    ldr r4, _LIT1
    ldr r1, [r7]
    mov r5, #0x0
    ldrb r0, [r1, #0x1c]
    ldrb r0, [r4, r0]
    cmp r0, #0x0
    ble .L_88
.L_5c:
    add r0, r1, r5, lsl #0x2
    ldr r0, [r0, #0x8]
    cmp r0, #0x0
    beq .L_70
    bl func_ov004_021fe224
.L_70:
    ldr r1, [r7]
    add r5, r5, #0x1
    ldrb r0, [r1, #0x1c]
    ldrb r0, [r4, r0]
    cmp r5, r0
    blt .L_5c
.L_88:
    ldr r0, [r1, #0x10]
    bl func_ov004_021ff0b4
    mov r1, r6
    mov r0, #0x1
    bl func_ov004_0220084c
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_022939e4
_LIT1: .word data_ov004_02209714
