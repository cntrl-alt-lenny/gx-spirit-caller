; func_ov004_021fd034 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c6c
        .extern func_ov004_021fbbbc
        .extern func_ov004_021fc2ac
        .extern func_ov004_021fccf4
        .extern func_ov004_021fcd0c
        .extern func_ov004_021fcdfc
        .global func_ov004_021fd034
        .arm
func_ov004_021fd034:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fc2ac
    cmp r0, #0x6
    addls pc, pc, r0, lsl #0x2
    b .L_1e0
    b .L_1e0
    b .L_34
    b .L_1e0
    b .L_1e0
    b .L_64
    b .L_64
    b .L_64
.L_34:
    ldr r1, _LIT0
    mov r0, #0x4
    ldr r1, [r1]
    add r1, r1, #0x600
    ldrh r3, [r1, #0x48]
    ldrh r2, [r1, #0x4a]
    add r1, r3, #0x1
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    bl func_ov004_021fbbbc
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_64:
    ldr r1, _LIT0
    mov r0, #0x0
    ldr r2, [r1]
    add r1, r2, #0x200
    ldrh r1, [r1]
    ldr ip, [r2, #0xaa4]
    mov r3, r1, lsr #0x1f
    rsb r2, r3, r1, lsl #0x1c
    add r2, r3, r2, ror #0x1c
    add r2, ip, r2, lsl #0x6
    bl func_ov004_021fcdfc
    bl func_ov004_021fcd0c
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrb r0, [r1, #0xa90]
    cmp r0, #0x1b
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    ldr r0, [r1, #0x204]
    cmp r0, #0x1e0
    movhi r0, #0x1b
    strhib r0, [r1, #0xa90]
    addhi sp, sp, #0x4
    ldmhiia sp!, {pc}
    bl func_ov004_021fccf4
    cmp r0, #0x10
    beq .L_dc
    bl func_ov004_021fccf4
    cmp r0, #0x20
    bne .L_f8
.L_dc:
    bl func_ov004_021fccf4
    ldr r0, _LIT0
    mov r1, #0xa
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0xa90]
    ldmia sp!, {pc}
.L_f8:
    bl func_ov004_021fccf4
    cmp r0, #0x40
    ldreq r0, _LIT0
    moveq r1, #0xb
    ldreq r0, [r0]
    addeq sp, sp, #0x4
    streqb r1, [r0, #0xa90]
    ldmeqia sp!, {pc}
    bl func_ov004_021fccf4
    cmp r0, #0xff
    ldreq r0, _LIT0
    moveq r1, #0x1b
    ldreq r0, [r0]
    addeq sp, sp, #0x4
    streqb r1, [r0, #0xa90]
    ldmeqia sp!, {pc}
    bl func_ov004_021fccf4
    cmp r0, #0x50
    ldreq r0, _LIT0
    moveq r1, #0x15
    ldreq r0, [r0]
    addeq sp, sp, #0x4
    streqb r1, [r0, #0xa90]
    ldmeqia sp!, {pc}
    bl func_ov004_021fccf4
    cmp r0, #0x60
    ldreq r0, _LIT0
    moveq r1, #0x18
    ldreq r0, [r0]
    addeq sp, sp, #0x4
    streqb r1, [r0, #0xa90]
    ldmeqia sp!, {pc}
    bl func_ov004_021fccf4
    cmp r0, #0x70
    ldreq r0, _LIT0
    moveq r1, #0x1b
    ldreq r0, [r0]
    addeq sp, sp, #0x4
    streqb r1, [r0, #0xa90]
    ldmeqia sp!, {pc}
    bl func_ov004_021fccf4
    cmp r0, #0x0
    ldreq r0, _LIT0
    moveq r1, #0x8
    ldreq r0, [r0]
    addeq sp, sp, #0x4
    streqb r1, [r0, #0xa90]
    ldmeqia sp!, {pc}
    bl func_ov004_021fccf4
    cmp r0, #0xbd
    ldreq r0, _LIT0
    moveq r1, #0x9
    ldreq r0, [r0]
    streqb r1, [r0, #0xa90]
    ldrne r0, _LIT0
    movne r1, #0x1f
    ldrne r0, [r0]
    strneb r1, [r0, #0xa90]
.L_1e0:
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c6c
