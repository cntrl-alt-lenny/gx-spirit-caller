; func_ov004_021f9c30 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022096b8
        .extern data_ov004_022096c4
        .extern data_ov004_022939e0
        .extern func_02092fc8
        .extern func_020938b0
        .extern func_02094688
        .extern func_0209e214
        .extern func_0209e694
        .extern func_0209ef7c
        .extern func_ov004_021f9614
        .extern func_ov004_021f9a34
        .extern func_ov004_021f9bf0
        .extern func_ov004_021ff6cc
        .extern func_ov004_021ff71c
        .extern func_ov004_02200900
        .global func_ov004_021f9c30
        .arm
func_ov004_021f9c30:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x54
    mov r4, r0
    ldr r0, _LIT0
    mov r1, #0x20
    bl func_ov004_021ff71c
    ldr r2, _LIT1
    add r1, r0, #0x1000
    str r0, [r2]
    str r4, [r1, #0x370]
    ldr r4, [r2]
    bl func_02092fc8
    add r2, r4, #0x1000
    str r0, [r2, #0xb78]
    str r1, [r2, #0xb7c]
    ldr r1, _LIT2
    mov r0, r4
    mov r2, #0x3
    bl func_0209ef7c
    cmp r0, #0x2
    bne .L_154
    ldr r5, _LIT1
    ldr r4, _LIT3
.L_5c:
    ldr r0, [r5]
    add r0, r0, r4
    bl func_0209e694
    ldr ip, [r5]
    add r0, ip, #0x1300
    ldrh r0, [r0, #0xb8]
    cmp r0, #0x2
    bne .L_5c
    ldr r0, _LIT4
    ldr lr, _LIT5
    add r5, ip, r0
    mov r4, #0x4
.L_8c:
    ldmia lr!, {r0, r1, r2, r3}
    stmia r5!, {r0, r1, r2, r3}
    subs r4, r4, #0x1
    bne .L_8c
    ldr r0, [lr]
    add r1, ip, #0xf00
    str r0, [r5]
    add r0, ip, #0x1000
    str r1, [r0, #0x374]
    bl func_0209e214
    ldr r1, _LIT1
    ldr r1, [r1]
    add r1, r1, #0x1300
    strh r0, [r1, #0x7c]
    add r0, sp, #0x0
    bl func_020938b0
    ldr r0, _LIT1
    ldr r1, _LIT6
    ldr r2, [r0]
    ldr r0, _LIT7
    add r1, r2, r1
    mov r2, #0x8
    bl func_02094688
    ldr r2, _LIT1
    mov r3, #0x1
    ldr r0, [r2]
    ldr r1, _LIT8
    add r0, r0, #0x1000
    strb r3, [r0, #0x391]
    ldr r2, [r2]
    ldrh r3, [sp, #0x18]
    add r1, r2, r1
    add r0, sp, #0x4
    mov r2, r3, lsl #0x1
    bl func_02094688
    bl func_ov004_021f9bf0
    cmp r0, #0x0
    beq .L_154
    mov r0, #0x0
    ldr r1, _LIT9
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200900
    ldr r1, _LIT1
    add sp, sp, #0x54
    ldr r1, [r1]
    add r1, r1, #0x1000
    str r0, [r1, #0xb80]
    mov r0, #0x1
    ldmia sp!, {r4, r5, pc}
.L_154:
    ldr r0, _LIT1
    bl func_ov004_021ff6cc
    mov r0, #0x0
    add sp, sp, #0x54
    ldmia sp!, {r4, r5, pc}
_LIT0: .word 0x00001ba0
_LIT1: .word data_ov004_022939e0
_LIT2: .word func_ov004_021f9a34
_LIT3: .word 0x000013b8
_LIT4: .word 0x00001374
_LIT5: .word data_ov004_022096c4
_LIT6: .word 0x00001388
_LIT7: .word data_ov004_022096b8
_LIT8: .word 0x00001394
_LIT9: .word func_ov004_021f9614
