; func_ov004_021f7494 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939c8
        .extern func_ov004_021f71d0
        .extern func_ov004_021f721c
        .extern func_ov004_021f72a8
        .extern func_ov004_021f731c
        .extern func_ov004_021f73c4
        .extern func_ov004_021f8968
        .extern func_ov004_021f8988
        .extern func_ov004_021ff888
        .global func_ov004_021f7494
        .arm
func_ov004_021f7494:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r2, #0x0
    ldr r1, [r0]
    strb r2, [r1, #0x1d]
    ldr r1, [r0]
    ldrb r0, [r1, #0x1c]
    cmp r0, #0x3
    addls pc, pc, r0, lsl #0x2
    b .L_1b0
    b .L_3c
    b .L_104
    b .L_110
    b .L_164
.L_3c:
    ldrb r0, [r1, #0x1e]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021f721c
    cmp r0, #0x4
    addls pc, pc, r0, lsl #0x2
    b .L_1b0
    b .L_1b0
    b .L_70
    b .L_d8
    b .L_e8
    b .L_f8
.L_70:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x1b]
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    mov r0, #0x16
    bl func_ov004_021f8988
    mov r0, #0x0
    bl func_ov004_021f8968
    ldr r0, _LIT0
    mov r2, #0x1
    ldr r1, [r0]
    strb r2, [r1, #0x1d]
    ldr r0, [r0]
    add r0, r0, #0x14
    bl func_ov004_021ff888
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r3, [r0]
    add sp, sp, #0x4
    ldrb r2, [r3, #0x1a]
    strb r2, [r3, #0x18]
    ldr r0, [r0]
    strb r1, [r0, #0x1c]
    ldmia sp!, {pc}
.L_d8:
    mov r0, #0x2
    bl func_ov004_021f731c
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_e8:
    mov r0, #0x3
    bl func_ov004_021f731c
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_f8:
    bl func_ov004_021f72a8
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_104:
    bl func_ov004_021f73c4
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_110:
    mov r0, #0x2
    bl func_ov004_021f71d0
    cmp r0, #0x2
    beq .L_144
    ldr r0, _LIT0
    mov r3, #0x5
    ldr r2, [r0]
    mov r1, #0x0
    strb r3, [r2, #0x1d]
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0x1c]
    ldmia sp!, {pc}
.L_144:
    bl func_ov004_021f721c
    cmp r0, #0x2
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x2
    bl func_ov004_021f731c
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_164:
    mov r0, #0x3
    bl func_ov004_021f71d0
    cmp r0, #0x3
    beq .L_198
    ldr r0, _LIT0
    mov r3, #0x7
    ldr r2, [r0]
    mov r1, #0x0
    strb r3, [r2, #0x1d]
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0x1c]
    ldmia sp!, {pc}
.L_198:
    bl func_ov004_021f721c
    cmp r0, #0x3
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x3
    bl func_ov004_021f731c
.L_1b0:
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939c8
