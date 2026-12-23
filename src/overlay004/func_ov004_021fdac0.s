; func_ov004_021fdac0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c6c
        .extern func_020a39ec
        .global func_ov004_021fdac0
        .arm
func_ov004_021fdac0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r2, [r0]
    ldrb r1, [r2, #0xa90]
    cmp r1, #0x1
    beq .L_3c
    cmp r1, #0x14
    beq .L_3c
    cmp r1, #0x17
    beq .L_3c
    cmp r1, #0x1a
    beq .L_3c
    cmp r1, #0x1d
    bne .L_60
.L_3c:
    mov r1, #0x22
    strb r1, [r2, #0xa90]
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0xaac]
    mov r0, #0x1
    ldmia sp!, {pc}
.L_60:
    cmp r1, #0x4
    beq .L_80
    cmp r1, #0x5
    beq .L_80
    cmp r1, #0x6
    beq .L_80
    cmp r1, #0xd
    bne .L_c8
.L_80:
    cmp r1, #0x4
    bne .L_9c
    ldr r0, [r2, #0xa98]
    cmp r0, #0x6
    addcc sp, sp, #0x4
    movcc r0, #0x0
    ldmccia sp!, {pc}
.L_9c:
    bl func_020a39ec
    ldr r0, _LIT0
    mov r3, #0x10
    ldr r1, [r0]
    mov r2, #0x2
    strb r3, [r1, #0xa90]
    ldr r1, [r0]
    add sp, sp, #0x4
    strb r2, [r1, #0xaac]
    mov r0, #0x1
    ldmia sp!, {pc}
.L_c8:
    add r0, r1, #0xf7
    and r0, r0, #0xff
    cmp r0, #0x1
    movls r0, #0x20
    strlsb r0, [r2, #0xa90]
    addls sp, sp, #0x4
    movls r0, #0x1
    ldmlsia sp!, {pc}
    cmp r1, #0xc
    moveq r0, #0x22
    streqb r0, [r2, #0xa90]
    addeq sp, sp, #0x4
    moveq r0, #0x1
    ldmeqia sp!, {pc}
    cmp r1, #0x2
    moveq r0, #0x0
    movne r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c6c
