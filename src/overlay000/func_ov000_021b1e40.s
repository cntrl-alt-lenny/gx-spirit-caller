; func_ov000_021b1e40 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern Task_PostLocked
        .extern data_02104f4c
        .extern data_02105989
        .extern data_ov000_021ba09c
        .extern data_ov000_021ba0ac
        .extern data_ov000_021ba0b8
        .extern data_ov000_021ba0c4
        .extern func_02018b94
        .extern func_0202ae1c
        .extern func_0202af40
        .extern func_0202b100
        .extern func_0202c0c0
        .extern func_0202c334
        .extern func_0202c3c8
        .extern func_0202c44c
        .extern func_020aadf8
        .extern func_020ab054
        .extern func_ov000_021b1af8
        .global func_ov000_021b1e40
        .arm
func_ov000_021b1e40:
    stmdb sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, lr}
    mov r8, r0
    bl func_02018b94
    mov r4, r0
    mov r0, r8
    bl func_ov000_021b1af8
    add r0, r0, #0x80
    mvn r1, #0x3
    mov r2, #0x0
    bl Task_PostLocked
    mov r7, #0x0
    mov r5, r0
    strb r7, [r5]
    ldrsb r0, [r8]
    mov r6, r7
    cmp r0, #0x0
    beq .L_20c
    ldr fp, _LIT0
    ldr r9, _LIT1
.L_4c:
    ldrsb r0, [r8, r6]
    cmp r0, #0x4f
    beq .L_d0
    cmp r0, #0x50
    beq .L_6c
    cmp r0, #0x59
    beq .L_130
    b .L_1f0
.L_6c:
    add r0, r8, r6
    mov r1, fp
    mov r2, #0xd
    bl func_020ab054
    cmp r0, #0x0
    bne .L_1f0
    ldrb r1, [r9, #0xa3c]
    ldr r0, [r9, #0x4]
    mov r1, r1, lsl #0x1d
    mov r1, r1, lsr #0x1d
    mov r0, r0, lsl #0x1d
    cmp r1, r0, lsr #0x1d
    ldreq sl, _LIT2
    beq .L_b0
    mov r0, #0x33
    bl func_0202c0c0
    mov sl, r0
.L_b0:
    add r0, r5, r7
    mov r1, sl
    bl func_020aadf8
    mov r0, sl
    bl func_ov000_021b1af8
    add r7, r7, r0
    add r6, r6, #0xd
    b .L_200
.L_d0:
    ldr r1, _LIT3
    add r0, r8, r6
    mov r2, #0x9
    bl func_020ab054
    cmp r0, #0x0
    bne .L_1f0
    ldr r0, [r9, #0x4]
    mov r0, r0, lsl #0x1d
    mov r0, r0, lsr #0x1d
    bl func_0202ae1c
    ldr r0, [r4, #0x14]
    mov r0, r0, lsl #0x2
    mov r0, r0, lsr #0x10
    bl func_0202b100
    mov sl, r0
    add r0, r5, r7
    mov r1, sl
    bl func_020aadf8
    mov r0, sl
    bl func_ov000_021b1af8
    add r7, r7, r0
    add r6, r6, #0x9
    bl func_0202af40
    b .L_200
.L_130:
    ldr r1, _LIT4
    add r0, r8, r6
    mov r2, #0xa
    bl func_020ab054
    cmp r0, #0x0
    bne .L_190
    ldr r0, [r9, #0x4]
    mov r0, r0, lsl #0x1d
    mov r0, r0, lsr #0x1d
    bl func_0202ae1c
    ldr r0, [r4, #0x18]
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    bl func_0202b100
    mov sl, r0
    add r0, r5, r7
    mov r1, sl
    bl func_020aadf8
    mov r0, sl
    bl func_ov000_021b1af8
    add r7, r7, r0
    add r6, r6, #0xa
    bl func_0202af40
    b .L_200
.L_190:
    ldr r1, _LIT5
    add r0, r8, r6
    mov r2, #0xa
    bl func_020ab054
    cmp r0, #0x0
    bne .L_1f0
    ldr r0, [r9, #0x4]
    mov r0, r0, lsl #0x1d
    mov r0, r0, lsr #0x1d
    bl func_0202c334
    ldr r0, [r4, #0x18]
    mov r0, r0, lsl #0x8
    mov r0, r0, lsr #0x18
    bl func_0202c44c
    mov sl, r0
    add r0, r5, r7
    mov r1, sl
    bl func_020aadf8
    mov r0, sl
    bl func_ov000_021b1af8
    add r7, r7, r0
    add r6, r6, #0xa
    bl func_0202c3c8
    b .L_200
.L_1f0:
    ldrsb r0, [r8, r6]
    add r6, r6, #0x1
    strb r0, [r5, r7]
    add r7, r7, #0x1
.L_200:
    ldrsb r0, [r8, r6]
    cmp r0, #0x0
    bne .L_4c
.L_20c:
    mov r1, #0x0
    mov r0, r5
    strb r1, [r5, r7]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov000_021ba09c
_LIT1: .word data_02104f4c
_LIT2: .word data_02105989
_LIT3: .word data_ov000_021ba0ac
_LIT4: .word data_ov000_021ba0b8
_LIT5: .word data_ov000_021ba0c4
