; func_ov004_021f26e8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022095e8
        .extern data_ov004_0220963c
        .extern data_ov004_02293bc8
        .extern data_ov004_02293bd0
        .extern data_ov004_02293bd4
        .extern func_ov004_021e3834
        .extern func_ov004_021e3ac0
        .extern func_ov004_021e3e28
        .extern func_ov004_021e78d0
        .extern func_ov004_021e7958
        .extern func_ov004_021f0378
        .extern func_ov004_021f085c
        .extern func_ov004_021f0944
        .extern func_ov004_021f1728
        .extern func_ov004_021f241c
        .extern func_ov004_021f2478
        .extern func_ov004_021f24d0
        .extern func_ov004_021f7954
        .extern func_ov004_021f8b00
        .extern func_ov004_021fe7f0
        .extern func_ov004_021ff18c
        .extern func_ov004_021ff97c
        .extern func_ov004_02200b60
        .global func_ov004_021f26e8
        .arm
func_ov004_021f26e8:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x8
    bl func_ov004_021f8b00
    mov r5, r0
    mov r0, #0x48
    mov r1, #0x4
    bl func_ov004_021ff97c
    ldr r1, _LIT0
    mov r2, #0xc
    str r0, [r1]
    ldrb r3, [r5, #0xf6]
    strb r3, [r0, #0x43]
    ldr r0, [r1]
    strb r2, [r0, #0x42]
    bl func_ov004_021f2478
    bl func_ov004_021f24d0
    ldr r0, _LIT1
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_70
    bl func_ov004_021e78d0
    ldr r1, _LIT2
    ldrb r2, [r5, #0xf4]
    ldrsb r1, [r1, r0]
    mov r0, #0x30
    add r2, r2, #0x1
    bl func_ov004_021e3834
    b .L_80
.L_70:
    mov r0, #0x45
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3834
.L_80:
    mov r0, #0x1
    bl func_ov004_021e3ac0
    bl func_ov004_021e3e28
    ldr r0, _LIT3
    mov r1, #0x37
    ldrh r3, [r0]
    ldr r2, _LIT4
    mov r0, #0x2
    mul r4, r3, r1
    smull r1, r3, r2, r4
    add r3, r4, r3
    mov r3, r3, asr #0x7
    mov r1, r4, lsr #0x1f
    add r3, r1, r3
    str r3, [sp]
    mov r1, #0x55
    mov r2, #0xf1
    mov r3, #0x41
    bl func_ov004_021f7954
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021ff18c
    ldr r6, _LIT0
    mov r4, #0x0
    ldr r2, [r6]
    ldr r1, _LIT5
    str r0, [r2, #0x14]
    ldrb r8, [r1, #0x1]
    mov r7, r4
.L_f4:
    mov r0, r7
    mov r1, r8
    bl func_ov004_021fe7f0
    ldr r1, [r6]
    add r1, r1, r4, lsl #0x2
    add r4, r4, #0x1
    str r0, [r1, #0x18]
    cmp r4, #0x7
    blt .L_f4
    ldrb r0, [r5, #0xe7]
    cmp r0, #0x1
    beq .L_130
    cmp r0, #0x2
    beq .L_164
    b .L_194
.L_130:
    mov r0, #0x0
    mov r1, #0x50
    bl func_ov004_021fe7f0
    ldr r1, _LIT0
    ldr r2, [r1]
    str r0, [r2, #0x34]
    ldr r0, [r1]
    ldr r1, [r0, #0x34]
    ldrh r0, [r1, #0x4]
    bic r0, r0, #0xc00
    orr r0, r0, #0xc00
    strh r0, [r1, #0x4]
    b .L_194
.L_164:
    mov r0, #0x0
    mov r1, #0x51
    bl func_ov004_021fe7f0
    ldr r1, _LIT0
    ldr r2, [r1]
    str r0, [r2, #0x34]
    ldr r0, [r1]
    ldr r1, [r0, #0x34]
    ldrh r0, [r1, #0x4]
    bic r0, r0, #0xc00
    orr r0, r0, #0xc00
    strh r0, [r1, #0x4]
.L_194:
    ldr r1, _LIT6
    mov r0, #0x1
    mov r2, #0x0
    mov r3, #0x6e
    bl func_ov004_02200b60
    ldr r2, _LIT0
    ldr r1, _LIT7
    ldr r2, [r2]
    mov r3, #0x78
    str r0, [r2, #0x3c]
    mov r0, #0x0
    mov r2, r0
    bl func_ov004_02200b60
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1]
    bl func_ov004_021f1728
    bl func_ov004_021f085c
    ldr r0, _LIT8
    bl func_ov004_021e7958
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_02293bd4
_LIT1: .word data_ov004_02293bc8
_LIT2: .word data_ov004_022095e8
_LIT3: .word data_ov004_02293bd0
_LIT4: .word 0xe1fc780f
_LIT5: .word data_ov004_0220963c
_LIT6: .word func_ov004_021f0944
_LIT7: .word func_ov004_021f0378
_LIT8: .word func_ov004_021f241c
