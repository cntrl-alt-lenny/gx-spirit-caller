; func_ov004_021fb404 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939e8
        .extern func_02097efc
        .extern func_02097f44
        .extern func_02098294
        .extern func_020a2324
        .extern func_020a2690
        .extern func_020a2afc
        .global func_ov004_021fb404
        .arm
func_ov004_021fb404:
    stmdb sp!, {r4, r5, r6, lr}
    sub sp, sp, #0x48
    mov r6, r0
    ldr r0, [r6]
    mov r4, #0x0
    cmp r0, #0x0
    moveq r5, r4
    beq .L_48
    add r0, sp, #0x0
    bl func_02098294
    ldr r1, [r6]
    add r0, sp, #0x0
    bl func_02097f44
    cmp r0, #0x0
    addeq sp, sp, #0x48
    moveq r0, r4
    ldmeqia sp!, {r4, r5, r6, pc}
    add r5, sp, #0x0
.L_48:
    mov r0, r5
    bl func_020a2afc
    cmp r0, #0x0
    beq .L_b4
    ldr r1, _LIT0
    ldr r0, [r1]
    add r2, r0, #0x2c
    add r0, r0, #0x1b000
    str r2, [r0, #0x144]
    ldr r0, [r1]
    add r0, r0, #0x1b000
    ldr r1, [r0, #0x144]
    cmp r1, #0x0
    beq .L_b4
    mov r0, r5
    mov r2, #0x10000
    bl func_020a2690
    cmp r0, #0x0
    beq .L_b4
    ldr r1, _LIT0
    mov r0, r6
    ldr r1, [r1]
    add r1, r1, #0x1b000
    ldr r1, [r1, #0x144]
    bl func_020a2324
    cmp r0, #0x0
    movne r4, #0x1
.L_b4:
    add r0, sp, #0x0
    cmp r5, r0
    bne .L_c4
    bl func_02097efc
.L_c4:
    mov r0, r4
    add sp, sp, #0x48
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_022939e8
