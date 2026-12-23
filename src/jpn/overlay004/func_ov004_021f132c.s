; func_ov004_021f132c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_02094500
        .extern func_020a72e0
        .extern func_ov004_021f0e3c
        .extern func_ov004_021f0ec4
        .extern func_ov004_021f88a0
        .global func_ov004_021f132c
        .arm
func_ov004_021f132c:
    stmdb sp!, {r4, r5, r6, lr}
    sub sp, sp, #0x28
    mov r6, r0
    mov r5, r1
    bl func_ov004_021f88a0
    cmp r6, #0x8
    addls pc, pc, r6, lsl #0x2
    b .L_194
    b .L_44
    b .L_58
    b .L_194
    b .L_e8
    b .L_10c
    b .L_130
    b .L_194
    b .L_154
    b .L_178
.L_44:
    mov r1, r5
    add r0, r0, #0x40
    bl func_ov004_021f0ec4
    add sp, sp, #0x28
    ldmia sp!, {r4, r5, r6, pc}
.L_58:
    ldrb r1, [r0, #0xe6]
    mov r1, r1, lsl #0x1e
    mov r1, r1, lsr #0x1e
    cmp r1, #0x3
    addls pc, pc, r1, lsl #0x2
    b .L_9c
    b .L_80
    b .L_88
    b .L_90
    b .L_98
.L_80:
    add sp, sp, #0x28
    ldmia sp!, {r4, r5, r6, pc}
.L_88:
    mov r4, #0xa
    b .L_9c
.L_90:
    mov r4, #0x1a
    b .L_9c
.L_98:
    mov r4, #0x20
.L_9c:
    ldrb r0, [r0, #0xe6]
    mov r1, #0x0
    mov r2, #0x21
    mov r0, r0, lsl #0x18
    mov r0, r0, lsr #0x1a
    cmp r0, #0x1
    addeq r0, r4, r4, lsr #0x1f
    moveq r4, r0, asr #0x1
    add r0, sp, #0x0
    bl func_02094500
    add r0, sp, #0x0
    mov r2, r4
    mov r1, #0x2a
    bl func_020a72e0
    add r0, sp, #0x0
    mov r1, r5
    bl func_ov004_021f0ec4
    add sp, sp, #0x28
    ldmia sp!, {r4, r5, r6, pc}
.L_e8:
    ldrb r1, [r0, #0xf5]
    cmp r1, #0x0
    addne sp, sp, #0x28
    ldmneia sp!, {r4, r5, r6, pc}
    mov r1, r5
    add r0, r0, #0xc0
    bl func_ov004_021f0e3c
    add sp, sp, #0x28
    ldmia sp!, {r4, r5, r6, pc}
.L_10c:
    ldrb r1, [r0, #0xf5]
    cmp r1, #0x0
    addne sp, sp, #0x28
    ldmneia sp!, {r4, r5, r6, pc}
    mov r1, r5
    add r0, r0, #0xf0
    bl func_ov004_021f0e3c
    add sp, sp, #0x28
    ldmia sp!, {r4, r5, r6, pc}
.L_130:
    ldrb r1, [r0, #0xf5]
    cmp r1, #0x0
    addne sp, sp, #0x28
    ldmneia sp!, {r4, r5, r6, pc}
    mov r1, r5
    add r0, r0, #0xc4
    bl func_ov004_021f0e3c
    add sp, sp, #0x28
    ldmia sp!, {r4, r5, r6, pc}
.L_154:
    ldrb r1, [r0, #0xf6]
    cmp r1, #0x0
    addne sp, sp, #0x28
    ldmneia sp!, {r4, r5, r6, pc}
    mov r1, r5
    add r0, r0, #0xc8
    bl func_ov004_021f0e3c
    add sp, sp, #0x28
    ldmia sp!, {r4, r5, r6, pc}
.L_178:
    ldrb r1, [r0, #0xf6]
    cmp r1, #0x0
    addne sp, sp, #0x28
    ldmneia sp!, {r4, r5, r6, pc}
    mov r1, r5
    add r0, r0, #0xcc
    bl func_ov004_021f0e3c
.L_194:
    add sp, sp, #0x28
    ldmia sp!, {r4, r5, r6, pc}
