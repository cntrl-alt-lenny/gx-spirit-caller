; func_ov004_021fd31c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a0c
        .extern func_020a38f8
        .extern func_ov004_021fb698
        .extern func_ov004_021fb6f4
        .extern func_ov004_021fc04c
        .extern func_ov004_021fcd80
        .extern func_ov004_021fcdbc
        .extern func_ov004_021fcdd4
        .extern func_ov004_021fcfc0
        .extern func_ov004_021fcff4
        .extern func_ov004_021fd1e0
        .extern func_ov004_021fd204
        .extern func_ov004_021fd778
        .global func_ov004_021fd31c
        .arm
func_ov004_021fd31c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    ldr r0, [r1]
    ldrb r2, [r0, #0xa90]
    cmp r2, #0x22
    addls pc, pc, r2, lsl #0x2
    b .L_408
    b .L_408
    b .L_ac
    b .L_f4
    b .L_100
    b .L_11c
    b .L_134
    b .L_134
    b .L_140
    b .L_14c
    b .L_14c
    b .L_14c
    b .L_158
    b .L_408
    b .L_408
    b .L_408
    b .L_408
    b .L_164
    b .L_180
    b .L_1a4
    b .L_1cc
    b .L_408
    b .L_210
    b .L_238
    b .L_408
    b .L_27c
    b .L_2a4
    b .L_408
    b .L_2e8
    b .L_310
    b .L_408
    b .L_404
    b .L_408
    b .L_398
    b .L_3c0
    b .L_408
.L_ac:
    ldrb r2, [r0, #0xaac]
    cmp r2, #0x1
    bne .L_cc
    mov r1, #0x0
    strb r1, [r0, #0xaac]
    bl func_ov004_021fd778
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_cc:
    cmp r2, #0x2
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r2, #0x0
    strb r2, [r0, #0xaac]
    ldr r0, [r1]
    mov r1, #0x22
    strb r1, [r0, #0xa90]
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_f4:
    bl func_ov004_021fd204
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_100:
    bl func_ov004_021fd1e0
    ldr r0, _LIT0
    mov r1, #0x4
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0xa90]
    ldmia sp!, {pc}
.L_11c:
    ldr r1, [r0, #0xa98]
    add r1, r1, #0x1
    str r1, [r0, #0xa98]
    bl func_ov004_021fcff4
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_134:
    bl func_ov004_021fcff4
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_140:
    bl func_ov004_021fcfc0
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_14c:
    bl func_ov004_021fcdd4
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_158:
    bl func_ov004_021fcdbc
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_164:
    mov r2, #0x0
    str r2, [r0, #0xa9c]
    ldr r0, [r1]
    mov r1, #0x11
    strb r1, [r0, #0xa90]
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_180:
    ldr r2, [r0, #0xa9c]
    add r1, r2, #0x1
    cmp r2, #0x1e
    str r1, [r0, #0xa9c]
    addls sp, sp, #0x4
    ldmlsia sp!, {pc}
    bl func_ov004_021fcd80
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_1a4:
    bl func_020a38f8
    ldr r0, _LIT0
    mov r3, #0x0
    ldr r2, [r0]
    mov r1, #0x16
    str r3, [r2, #0xa9c]
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0xa90]
    ldmia sp!, {pc}
.L_1cc:
    ldr r2, [r0, #0xa9c]
    add r1, r2, #0x1
    cmp r2, #0x1e
    str r1, [r0, #0xa9c]
    addls sp, sp, #0x4
    ldmlsia sp!, {pc}
    bl func_ov004_021fc04c
    cmp r0, #0x1
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021fb698
    ldr r0, _LIT0
    mov r1, #0x14
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0xa90]
    ldmia sp!, {pc}
.L_210:
    bl func_ov004_021fb6f4
    ldr r0, _LIT0
    mov r3, #0x0
    ldr r2, [r0]
    mov r1, #0x16
    str r3, [r2, #0xa9c]
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0xa90]
    ldmia sp!, {pc}
.L_238:
    ldr r2, [r0, #0xa9c]
    add r1, r2, #0x1
    cmp r2, #0x1e
    str r1, [r0, #0xa9c]
    addls sp, sp, #0x4
    ldmlsia sp!, {pc}
    bl func_ov004_021fc04c
    cmp r0, #0x1
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021fb698
    ldr r0, _LIT0
    mov r1, #0x17
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0xa90]
    ldmia sp!, {pc}
.L_27c:
    bl func_ov004_021fb6f4
    ldr r0, _LIT0
    mov r3, #0x0
    ldr r2, [r0]
    mov r1, #0x19
    str r3, [r2, #0xa9c]
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0xa90]
    ldmia sp!, {pc}
.L_2a4:
    ldr r2, [r0, #0xa9c]
    add r1, r2, #0x1
    cmp r2, #0x1e
    str r1, [r0, #0xa9c]
    addls sp, sp, #0x4
    ldmlsia sp!, {pc}
    bl func_ov004_021fc04c
    cmp r0, #0x1
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021fb698
    ldr r0, _LIT0
    mov r1, #0x1a
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0xa90]
    ldmia sp!, {pc}
.L_2e8:
    bl func_ov004_021fb6f4
    ldr r0, _LIT0
    mov r3, #0x0
    ldr r2, [r0]
    mov r1, #0x1c
    str r3, [r2, #0xa9c]
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0xa90]
    ldmia sp!, {pc}
.L_310:
    ldr r2, [r0, #0xa9c]
    add r1, r2, #0x1
    cmp r2, #0x1e
    str r1, [r0, #0xa9c]
    addls sp, sp, #0x4
    ldmlsia sp!, {pc}
    bl func_ov004_021fc04c
    cmp r0, #0x1
    bne .L_350
    bl func_ov004_021fb698
    ldr r0, _LIT0
    mov r1, #0x1d
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0xa90]
    ldmia sp!, {pc}
.L_350:
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldr r1, [r1]
    ldr r2, _LIT2
    ldr r3, [r1, #0xa9c]
    umull r0, r1, r3, r0
    mov r1, r1, lsr #0x4
    umull r0, r1, r2, r1
    sub r1, r3, r0
    cmp r1, #0x1
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    cmp r3, #0x37
    addls sp, sp, #0x4
    ldmlsia sp!, {pc}
    bl func_ov004_021fb6f4
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_398:
    bl func_ov004_021fb6f4
    ldr r0, _LIT0
    mov r3, #0x0
    ldr r2, [r0]
    mov r1, #0x21
    str r3, [r2, #0xa9c]
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0xa90]
    ldmia sp!, {pc}
.L_3c0:
    ldr r2, [r0, #0xa9c]
    add r1, r2, #0x1
    cmp r2, #0x1e
    str r1, [r0, #0xa9c]
    addls sp, sp, #0x4
    ldmlsia sp!, {pc}
    bl func_ov004_021fc04c
    cmp r0, #0x1
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021fb698
    ldr r0, _LIT0
    mov r1, #0x22
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0xa90]
    ldmia sp!, {pc}
.L_404:
    bl func_ov004_021fb6f4
.L_408:
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a0c
_LIT1: .word 0x88888889
_LIT2: .word 0x0000001e
