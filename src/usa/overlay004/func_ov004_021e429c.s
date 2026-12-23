; func_ov004_021e429c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02208f9c
        .extern data_ov004_022938bc
        .extern func_ov004_021e4720
        .extern func_ov004_021f8988
        .global func_ov004_021e429c
        .arm
func_ov004_021e429c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r2, _LIT0
    ldr r3, _LIT1
    ldr ip, [r2]
    add r1, ip, #0x100
    ldrsb lr, [r1, #0x21]
    add r1, r3, lr, lsl #0x2
    ldrsb r1, [r0, r1]
    strb r1, [ip, #0x121]
    ldr r1, [r2]
    add r2, r1, #0x100
    ldrsb r2, [r2, #0x21]
    cmp r2, #0x2e
    bne .L_48
    cmp r0, #0x3
    streqb lr, [r1, #0x120]
    beq .L_468
.L_48:
    cmp r2, #0x33
    bne .L_68
    cmp r0, #0x1
    beq .L_60
    cmp r0, #0x3
    bne .L_68
.L_60:
    strb lr, [r1, #0x120]
    b .L_468
.L_68:
    cmp r2, #0x34
    bne .L_8c
    cmp r0, #0x1
    beq .L_80
    cmp r0, #0x3
    bne .L_8c
.L_80:
    cmp lr, #0x2e
    strneb lr, [r1, #0x120]
    b .L_468
.L_8c:
    mvn r0, #0x0
    cmp r2, r0
    bne .L_c8
    add r0, r1, #0x100
    ldrsb r0, [r0, #0x20]
    cmp r0, #0x23
    beq .L_b0
    cmp r0, #0x32
    bne .L_bc
.L_b0:
    mov r0, #0x23
    strb r0, [r1, #0x121]
    b .L_468
.L_bc:
    mov r0, #0x22
    strb r0, [r1, #0x121]
    b .L_468
.L_c8:
    mvn r0, #0x1
    cmp r2, r0
    bne .L_190
    add r0, r1, #0x100
    ldrsb r0, [r0, #0x20]
    cmp r0, #0x26
    bgt .L_124
    cmp r0, #0x26
    bge .L_160
    cmp r0, #0x5
    bgt .L_118
    cmp r0, #0x0
    addge pc, pc, r0, lsl #0x2
    b .L_184
    b .L_148
    b .L_154
    b .L_184
    b .L_160
    b .L_16c
    b .L_178
.L_118:
    cmp r0, #0x24
    beq .L_154
    b .L_184
.L_124:
    cmp r0, #0x28
    bgt .L_140
    cmp r0, #0x28
    bge .L_178
    cmp r0, #0x27
    beq .L_16c
    b .L_184
.L_140:
    cmp r0, #0x31
    bne .L_184
.L_148:
    mov r0, #0x31
    strb r0, [r1, #0x121]
    b .L_468
.L_154:
    mov r0, #0x24
    strb r0, [r1, #0x121]
    b .L_468
.L_160:
    mov r0, #0x26
    strb r0, [r1, #0x121]
    b .L_468
.L_16c:
    mov r0, #0x27
    strb r0, [r1, #0x121]
    b .L_468
.L_178:
    mov r0, #0x28
    strb r0, [r1, #0x121]
    b .L_468
.L_184:
    mov r0, #0x25
    strb r0, [r1, #0x121]
    b .L_468
.L_190:
    mvn r0, #0x2
    cmp r2, r0
    bne .L_294
    add r0, r1, #0x100
    ldrsb r0, [r0, #0x20]
    cmp r0, #0x23
    bgt .L_204
    cmp r0, #0x23
    bge .L_27c
    cmp r0, #0xb
    bgt .L_1f8
    cmp r0, #0x0
    addge pc, pc, r0, lsl #0x2
    b .L_288
    b .L_288
    b .L_288
    b .L_288
    b .L_288
    b .L_288
    b .L_288
    b .L_24c
    b .L_258
    b .L_288
    b .L_264
    b .L_270
    b .L_27c
.L_1f8:
    cmp r0, #0x22
    beq .L_27c
    b .L_288
.L_204:
    cmp r0, #0x2a
    bgt .L_220
    cmp r0, #0x2a
    bge .L_258
    cmp r0, #0x29
    beq .L_24c
    b .L_288
.L_220:
    cmp r0, #0x32
    bgt .L_288
    cmp r0, #0x2c
    blt .L_288
    cmp r0, #0x2c
    beq .L_264
    cmp r0, #0x2d
    beq .L_270
    cmp r0, #0x32
    beq .L_27c
    b .L_288
.L_24c:
    mov r0, #0x29
    strb r0, [r1, #0x121]
    b .L_468
.L_258:
    mov r0, #0x2a
    strb r0, [r1, #0x121]
    b .L_468
.L_264:
    mov r0, #0x2c
    strb r0, [r1, #0x121]
    b .L_468
.L_270:
    mov r0, #0x2d
    strb r0, [r1, #0x121]
    b .L_468
.L_27c:
    mov r0, #0x2e
    strb r0, [r1, #0x121]
    b .L_468
.L_288:
    mov r0, #0x2b
    strb r0, [r1, #0x121]
    b .L_468
.L_294:
    mvn r0, #0x3
    cmp r2, r0
    bne .L_35c
    add r0, r1, #0x100
    ldrsb r0, [r0, #0x20]
    cmp r0, #0x26
    bgt .L_2f0
    cmp r0, #0x26
    bge .L_32c
    cmp r0, #0x5
    bgt .L_2e4
    cmp r0, #0x0
    addge pc, pc, r0, lsl #0x2
    b .L_350
    b .L_314
    b .L_320
    b .L_350
    b .L_32c
    b .L_338
    b .L_344
.L_2e4:
    cmp r0, #0x24
    beq .L_320
    b .L_350
.L_2f0:
    cmp r0, #0x28
    bgt .L_30c
    cmp r0, #0x28
    bge .L_344
    cmp r0, #0x27
    beq .L_338
    b .L_350
.L_30c:
    cmp r0, #0x31
    bne .L_350
.L_314:
    mov r0, #0x0
    strb r0, [r1, #0x121]
    b .L_468
.L_320:
    mov r0, #0x1
    strb r0, [r1, #0x121]
    b .L_468
.L_32c:
    mov r0, #0x3
    strb r0, [r1, #0x121]
    b .L_468
.L_338:
    mov r0, #0x4
    strb r0, [r1, #0x121]
    b .L_468
.L_344:
    mov r0, #0x5
    strb r0, [r1, #0x121]
    b .L_468
.L_350:
    mov r0, #0x2
    strb r0, [r1, #0x121]
    b .L_468
.L_35c:
    mvn r0, #0x4
    cmp r2, r0
    bne .L_468
    add r0, r1, #0x100
    ldrsb r0, [r0, #0x20]
    cmp r0, #0x23
    bgt .L_3d0
    cmp r0, #0x23
    bge .L_454
    cmp r0, #0xb
    bgt .L_3c4
    cmp r0, #0x0
    addge pc, pc, r0, lsl #0x2
    b .L_460
    b .L_460
    b .L_460
    b .L_460
    b .L_460
    b .L_460
    b .L_460
    b .L_418
    b .L_424
    b .L_460
    b .L_430
    b .L_43c
    b .L_448
.L_3c4:
    cmp r0, #0x22
    beq .L_448
    b .L_460
.L_3d0:
    cmp r0, #0x2a
    bgt .L_3ec
    cmp r0, #0x2a
    bge .L_424
    cmp r0, #0x29
    beq .L_418
    b .L_460
.L_3ec:
    cmp r0, #0x32
    bgt .L_460
    cmp r0, #0x2c
    blt .L_460
    cmp r0, #0x2c
    beq .L_430
    cmp r0, #0x2d
    beq .L_43c
    cmp r0, #0x32
    beq .L_454
    b .L_460
.L_418:
    mov r0, #0x6
    strb r0, [r1, #0x121]
    b .L_468
.L_424:
    mov r0, #0x7
    strb r0, [r1, #0x121]
    b .L_468
.L_430:
    mov r0, #0x9
    strb r0, [r1, #0x121]
    b .L_468
.L_43c:
    mov r0, #0xa
    strb r0, [r1, #0x121]
    b .L_468
.L_448:
    mov r0, #0xb
    strb r0, [r1, #0x121]
    b .L_468
.L_454:
    mov r0, #0x32
    strb r0, [r1, #0x121]
    b .L_468
.L_460:
    mov r0, #0x8
    strb r0, [r1, #0x121]
.L_468:
    bl func_ov004_021e4720
    mov r0, #0x8
    bl func_ov004_021f8988
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022938bc
_LIT1: .word data_ov004_02208f9c
