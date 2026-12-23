; func_ov004_021e0de0 - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220a0e8
        .extern data_ov004_02292330
        .extern data_ov004_02292340
        .extern data_ov004_02292344
        .extern data_ov004_0229234c
        .extern data_ov004_02292364
        .extern data_ov004_02292368
        .extern data_ov004_02292380
        .extern data_ov004_022923dc
        .extern data_ov004_02292404
        .extern data_ov004_0229240c
        .extern data_ov004_02292610
        .extern data_ov004_02292710
        .extern data_ov004_02292864
        .extern data_ov004_02293064
        .extern func_0206ec40
        .extern func_0206ed08
        .extern func_0206ee2c
        .extern func_0206ee58
        .extern func_02091680
        .extern func_ov004_021def00
        .extern func_ov004_021df218
        .extern func_ov004_021df23c
        .extern func_ov004_021e11fc
        .extern func_ov004_021e1460
        .extern func_ov004_021e162c
        .extern func_ov004_021e1758
        .extern func_ov004_021e17fc
        .extern func_ov004_021e185c
        .extern func_ov004_021e193c
        .extern func_ov004_021e19d0
        .extern func_ov004_021e1a94
        .extern func_ov004_021e1b90
        .extern func_ov004_021e1c00
        .extern func_ov004_021e2128
        .extern func_ov004_021e24c8
        .global func_ov004_021e0de0
        .thumb
func_ov004_021e0de0:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x64
    mov r4, #0x0
    mov r0, #0x4
    mvn r0, r0
    str r0, [sp, #0x4]
    str r4, [sp, #0x40]
    str r4, [sp, #0x8]
    str r4, [sp, #0xc]
    ldr r6, _LIT0
    mov r0, #0x1
    str r0, [r6]
    str r4, [sp, #0x10]
    str r4, [sp, #0x18]
    str r4, [sp, #0x2c]
    str r4, [sp, #0x34]
    mvn r0, r0
    str r0, [sp, #0x14]
    str r4, [sp, #0x38]
    str r4, [sp, #0x24]
    mvn r0, r4
    str r0, [sp, #0x28]
    mov r0, #0x3
    mvn r0, r0
    str r0, [sp, #0x20]
    mov r0, #0x2
    mvn r0, r0
    str r0, [sp, #0x1c]
    str r4, [sp, #0x3c]
    b .L_3e4
.L_3c:
    ldr r0, _LIT1
    bl func_02091680
    ldr r0, [r6]
    cmp r0, #0xa
    bls .L_4a
    b .L_3e4
.L_4a:
    add r0, r0, r0
    add r0, pc
    ldrh r0, [r0, #0x8]
    lsl r0, r0, #0x10
    asr r0, r0, #0x10
    add r0, pc
    bx r0
.L_58:
    .short .L_3e4 - .L_58 + 1
    .short .L_6e - .L_58 + 1
    .short .L_8e - .L_58 + 1
    .short .L_a4 - .L_58 + 1
    .short .L_f4 - .L_58 + 1
    .short .L_15e - .L_58 + 1
    .short .L_180 - .L_58 + 1
    .short .L_228 - .L_58 + 1
    .short .L_286 - .L_58 + 1
    .short .L_308 - .L_58 + 1
    .short .L_362 - .L_58 + 1
.L_6e:
    bl func_ov004_021e1c00
    str r0, [sp, #0x4]
    cmp r0, #0x1
    beq .L_7e
    mov r0, #0x1
    str r0, [sp, #0xc]
    b .L_3e4
.L_7e:
    mov r1, #0x3
    ldr r0, _LIT2
    str r1, [r0]
    bl func_ov004_021def00
    mov r0, #0x2
    str r0, [r6]
    b .L_3e4
.L_8e:
    bl func_ov004_021e2128
    str r0, [sp, #0x4]
    cmp r0, #0x1
    beq .L_9e
    mov r0, #0x1
    str r0, [sp, #0xc]
    b .L_3e4
.L_9e:
    mov r0, #0x3
    str r0, [r6]
    b .L_3e4
.L_a4:
    mov r0, #0x2
    lsl r1, r0, #0x0
    ldr r2, [sp, #0x10]
    bl func_0206ee58
    add r4, r0, #0x0
    cmp r4, #0x0
    bge .L_be
    ldr r0, [sp, #0x14]
    str r0, [sp, #0x4]
    mov r0, #0x1
    str r0, [sp, #0xc]
    b .L_3e4
.L_be:
    ldr r2, [sp, #0x18]
    add r1, sp, #0x44
    str r2, [r1]
    str r2, [r1, #0x4]
    mov r2, #0x8
    add r1, sp, #0x44
    strb r2, [r1]
    mov r2, #0x2
    strb r2, [r1, #0x1]
    ldr r2, _LIT3
    strh r2, [r1, #0x2]
    ldr r1, [sp, #0x18]
    str r1, [sp, #0x48]
    add r1, sp, #0x44
    bl func_0206ee2c
    str r0, [sp, #0x4]
    cmp r0, #0x0
    bge .L_ee
    ldr r0, [sp, #0x14]
    str r0, [sp, #0x4]
    mov r0, #0x1
    str r0, [sp, #0xc]
    b .L_3e4
.L_ee:
    mov r0, #0x4
    str r0, [r6]
    b .L_3e4
.L_f4:
    bl func_ov004_021df218
    ldr r1, _LIT4
    ldr r1, [r1]
    cmp r0, r1
    bcc .L_110
    add r0, r4, #0x0
    bl func_0206ec40
    ldr r0, [sp, #0x1c]
    str r0, [sp, #0x4]
    mov r0, #0x1
    str r0, [sp, #0xc]
    b .L_3e4
.L_110:
    mov r1, #0x8
    add r0, sp, #0x44
    strb r1, [r0, #0x8]
    ldr r0, _LIT5
    add r1, sp, #0x4c
    bl func_ov004_021e162c
    add r0, sp, #0x4c
    str r0, [sp]
    add r0, r4, #0x0
    ldr r1, _LIT6
    ldr r2, _LIT7
    mov r3, #0x4
    bl func_0206ed08
    cmp r0, #0x0
    bgt .L_134
    b .L_3e4
.L_134:
    ldr r0, _LIT6
    ldr r1, _LIT8
    bl func_ov004_021e185c
    cmp r0, #0x0
    bne .L_142
    b .L_3e4
.L_142:
    bl func_ov004_021df218
    ldr r1, _LIT9
    add r1, r0, r1
    ldr r0, _LIT4
    str r1, [r0]
    mov r0, #0x5
    str r0, [r6]
    mov r1, #0x4
    ldr r0, _LIT2
    str r1, [r0]
    bl func_ov004_021def00
    b .L_3e4
.L_15e:
    ldr r0, _LIT6
    bl func_ov004_021e1758
    add r3, r0, #0x0
    ldr r0, _LIT10
    str r3, [r0]
    add r0, r4, #0x0
    add r1, sp, #0x4c
    ldr r2, _LIT6
    bl func_ov004_021e1b90
    bl func_ov004_021df218
    str r0, [sp, #0x40]
    mov r0, #0x6
    str r0, [r6]
    b .L_3e4
.L_180:
    bl func_ov004_021df218
    ldr r1, _LIT4
    ldr r1, [r1]
    cmp r0, r1
    bcc .L_19c
    add r0, r4, #0x0
    bl func_0206ec40
    ldr r0, [sp, #0x20]
    str r0, [sp, #0x4]
    mov r0, #0x1
    str r0, [sp, #0xc]
    b .L_3e4
.L_19c:
    add r0, sp, #0x4c
    str r0, [sp]
    add r0, r4, #0x0
    ldr r1, _LIT6
    ldr r2, _LIT7
    mov r3, #0x4
    bl func_0206ed08
    cmp r0, #0x0
    ble .L_212
    ldr r0, _LIT6
    mov r1, #0x3
    ldr r2, _LIT11
    ldr r3, _LIT5
    bl func_ov004_021e17fc
    cmp r0, #0x0
    beq .L_212
    ldr r0, _LIT11
    add r1, sp, #0x54
    add r2, sp, #0x58
    bl func_ov004_021e1a94
    add r5, r0, #0x0
    ldr r1, [sp, #0x54]
    ldr r0, _LIT12
    cmp r1, r0
    beq .L_1d6
    b .L_3e4
.L_1d6:
    bl func_ov004_021df218
    str r0, [sp, #0x5c]
    ldr r2, _LIT13
    mov r1, #0x8
.L_1e0:
    ldrb r0, [r5]
    add r5, r5, #0x1
    strb r0, [r2]
    add r2, r2, #0x1
    sub r1, r1, #0x1
    cmp r1, #0x0
    bne .L_1e0
    ldr r0, _LIT14
    add r1, sp, #0x5c
    mov r2, #0x4
    bl func_ov004_021df23c
    ldr r0, [sp, #0x24]
    str r0, [sp, #0x8]
    mov r0, #0x7
    str r0, [r6]
    mov r1, #0x5
    ldr r0, _LIT2
    str r1, [r0]
    ldr r1, [sp, #0x28]
    ldr r0, _LIT4
    str r1, [r0]
    bl func_ov004_021def00
    b .L_3e4
.L_212:
    bl func_ov004_021df218
    ldr r2, _LIT15
    ldr r1, [sp, #0x40]
    add r1, r1, r2
    cmp r0, r1
    bcs .L_222
    b .L_3e4
.L_222:
    mov r0, #0x5
    str r0, [r6]
    b .L_3e4
.L_228:
    ldr r0, _LIT11
    ldr r1, _LIT16
    ldr r2, _LIT14
    mov r3, #0x8
    bl func_ov004_021e193c
    ldr r1, _LIT17
    str r0, [r1]
    ldr r0, _LIT5
    str r0, [sp]
    ldr r0, _LIT6
    mov r1, #0x4
    ldr r2, _LIT11
    ldr r3, _LIT17
    ldr r3, [r3]
    bl func_ov004_021e19d0
    add r3, r0, #0x0
    ldr r0, _LIT10
    str r3, [r0]
    add r0, r4, #0x0
    add r1, sp, #0x4c
    ldr r2, _LIT6
    bl func_ov004_021e1b90
    bl func_ov004_021df218
    str r0, [sp, #0x40]
    ldr r7, _LIT18
    ldr r0, [sp, #0x2c]
    lsl r1, r0, #0x0
    lsl r2, r0, #0x0
    lsl r3, r0, #0x0
    mov r5, #0x12
    str r5, [sp, #0x30]
.L_26e:
    stmia r7!, {r0, r1, r2, r3}
    stmia r7!, {r0, r1, r2, r3}
    ldr r5, [sp, #0x30]
    sub r5, r5, #0x1
    str r5, [sp, #0x30]
    cmp r5, #0x0
    bne .L_26e
    stmia r7!, {r0, r1, r2, r3}
    str r0, [r7]
    mov r0, #0x8
    str r0, [r6]
    b .L_3e4
.L_286:
    add r0, sp, #0x4c
    str r0, [sp]
    add r0, r4, #0x0
    ldr r1, _LIT6
    ldr r2, _LIT7
    mov r3, #0x4
    bl func_0206ed08
    cmp r0, #0x0
    ble .L_2da
    ldr r0, _LIT6
    mov r1, #0x5
    ldr r2, _LIT11
    ldr r3, _LIT13
    bl func_ov004_021e17fc
    ldr r1, _LIT17
    str r0, [r1]
    cmp r0, #0x0
    beq .L_2da
    ldr r0, _LIT11
    bl func_ov004_021e1460
    cmp r0, #0x0
    beq .L_2da
    ldr r1, _LIT19
    ldr r0, [sp, #0x3c]
    ldrsb r0, [r1, r0]
    cmp r0, #0x0
    beq .L_2ca
    mov r1, #0x1
    ldr r0, _LIT20
    strb r1, [r0]
    b .L_2d0
.L_2ca:
    ldr r1, [sp, #0x34]
    ldr r0, _LIT20
    strb r1, [r0]
.L_2d0:
    ldr r0, [sp, #0x38]
    str r0, [sp, #0x8]
    mov r0, #0x9
    str r0, [r6]
    b .L_3e4
.L_2da:
    bl func_ov004_021df218
    ldr r2, _LIT15
    ldr r1, [sp, #0x40]
    add r1, r1, r2
    cmp r0, r1
    bcc .L_3e4
    ldr r0, [sp, #0x8]
    add r0, r0, #0x1
    str r0, [sp, #0x8]
    cmp r0, #0xa
    blt .L_302
    add r0, r4, #0x0
    bl func_0206ec40
    ldr r0, [sp, #0x14]
    str r0, [sp, #0x4]
    mov r0, #0x1
    str r0, [sp, #0xc]
    b .L_3e4
.L_302:
    mov r0, #0x7
    str r0, [r6]
    b .L_3e4
.L_308:
    ldr r0, _LIT11
    ldr r1, _LIT21
    ldr r2, _LIT20
    mov r3, #0x1
    bl func_ov004_021e193c
    ldr r1, _LIT17
    str r0, [r1]
    ldr r0, _LIT13
    str r0, [sp]
    ldr r0, _LIT6
    mov r1, #0x6
    ldr r2, _LIT11
    ldr r3, _LIT17
    ldr r3, [r3]
    bl func_ov004_021e19d0
    ldr r1, _LIT10
    str r0, [r1]
    bl func_ov004_021e24c8
    cmp r0, #0x7
    beq .L_348
    bl func_ov004_021df218
    ldr r1, _LIT15
    add r0, r0, r1
    str r0, [sp, #0x40]
    mov r0, #0xa
    str r0, [sp, #0x8]
    str r0, [r6]
    b .L_3e4
.L_348:
    add r0, r4, #0x0
    add r1, sp, #0x4c
    ldr r2, _LIT6
    ldr r3, _LIT10
    ldr r3, [r3]
    bl func_ov004_021e1b90
    bl func_ov004_021df218
    str r0, [sp, #0x40]
    mov r0, #0xa
    str r0, [r6]
    b .L_3e4
.L_362:
    bl func_ov004_021df218
    ldr r2, _LIT15
    ldr r1, [sp, #0x40]
    add r1, r1, r2
    cmp r0, r1
    bcc .L_3e4
    ldr r0, [sp, #0x8]
    add r0, r0, #0x1
    str r0, [sp, #0x8]
    cmp r0, #0xa
    blt .L_3e0
    mov r0, #0x1
    str r0, [sp, #0xc]
    bl func_ov004_021e11fc
    str r0, [sp, #0x4]
    b .L_3e4
    .short 0x46c0
_LIT0: .word data_ov004_0229234c
_LIT1: .word 0x000001f4
_LIT2: .word data_ov004_02292368
_LIT3: .word 0x000001e6
_LIT4: .word data_ov004_0220a0e8
_LIT5: .word data_ov004_022923dc
_LIT6: .word data_ov004_02293064
_LIT7: .word 0x00000800
_LIT8: .word data_ov004_02292380
_LIT9: .word 0x00007530
_LIT10: .word data_ov004_02292344
_LIT11: .word data_ov004_02292864
_LIT12: .word 0x00000101
_LIT13: .word data_ov004_02292404
_LIT14: .word data_ov004_0229240c
_LIT15: .word 0x000003e8
_LIT16: .word 0x00000102
_LIT17: .word data_ov004_02292364
_LIT18: .word data_ov004_02292610
_LIT19: .word data_ov004_02292710
_LIT20: .word data_ov004_02292330
_LIT21: .word 0x00000301
.L_3e0:
    mov r0, #0x9
    str r0, [r6]
.L_3e4:
    ldr r0, [sp, #0xc]
    cmp r0, #0x0
    bne .L_3f4
    ldr r0, _LIT22
    ldr r0, [r0]
    cmp r0, #0x0
    bne .L_3f4
    b .L_3c
.L_3f4:
    cmp r4, #0x0
    beq .L_3fe
    add r0, r4, #0x0
    bl func_0206ec40
.L_3fe:
    ldr r0, _LIT22
    ldr r0, [r0]
    cmp r0, #0x0
    beq .L_40c
    mov r0, #0x7
    mvn r0, r0
    str r0, [sp, #0x4]
.L_40c:
    ldr r0, [sp, #0x4]
    add sp, #0x64
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
    .short 0x46c0
_LIT22: .word data_ov004_02292340
