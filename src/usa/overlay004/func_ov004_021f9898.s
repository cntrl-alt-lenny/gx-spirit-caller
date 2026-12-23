; func_ov004_021f9898 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022096b0
        .extern data_ov004_022096b8
        .extern data_ov004_022939e0
        .extern func_020927e4
        .extern func_02094688
        .extern func_020a734c
        .global func_ov004_021f9898
        .arm
func_ov004_021f9898:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x1c
    str r0, [sp]
    ldrh r0, [r0, #0xe]
    mov fp, #0x0
    cmp r0, #0x0
    addle sp, sp, #0x1c
    ldmleia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
    mov r0, #0x1
    str r0, [sp, #0x14]
    mov r0, #0xc0
    str r0, [sp, #0x4]
    mov r0, #0x8
    ldr r4, _LIT0
    str fp, [sp, #0x18]
    str fp, [sp, #0xc]
    str fp, [sp, #0x10]
    mov r5, #0x6
    str r0, [sp, #0x8]
.L_4c:
    ldr r0, [sp]
    ldr r1, [sp, #0x4]
    add r0, r0, fp, lsl #0x2
    ldr sl, [r0, #0x10]
    mov r0, sl
    bl func_020927e4
    ldr r1, _LIT1
    ldr r2, [sp, #0x8]
    add r0, sl, #0xc
    bl func_020a734c
    cmp r0, #0x0
    bne .L_174
    ldr r0, _LIT2
    ldr r9, [sp, #0xc]
    ldr r7, [r0]
    add r6, sl, #0x4
    add r8, r7, #0x1300
.L_90:
    mov r0, r6
    mov r1, r8
    mov r2, r5
    bl func_020a734c
    cmp r0, #0x0
    bne .L_f0
    mov r0, #0x7
    mla r0, r9, r0, r7
    add r0, r0, #0x1000
    ldrb r0, [r0, #0x306]
    cmp r0, #0x0
    bne .L_174
    ldrb r0, [sl, #0x15]
    ands r0, r0, #0x1
    beq .L_174
    add r0, r7, #0x1000
    ldr r1, [r0, #0x370]
    cmp r1, #0x0
    addeq sp, sp, #0x1c
    ldmeqia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
    mov r0, #0x1
    blx r1
    add sp, sp, #0x1c
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
.L_f0:
    add r8, r8, #0x7
    add r9, r9, #0x1
    cmp r9, #0x10
    blt .L_90
    ldr r6, [sp, #0x10]
    add r8, r7, #0x1300
.L_108:
    mov r0, r8
    mov r1, r4
    mov r2, r5
    bl func_020a734c
    cmp r0, #0x0
    bne .L_164
    mov r0, #0x7
    add r1, r7, #0x1300
    mul r7, r6, r0
    add r1, r1, r7
    add r0, sl, #0x4
    mov r2, r5
    bl func_02094688
    ldrb r0, [sl, #0x15]
    ands r0, r0, #0x1
    ldr r0, _LIT2
    ldrne r1, [sp, #0x14]
    ldr r0, [r0]
    ldreq r1, [sp, #0x18]
    add r0, r0, r7
    add r0, r0, #0x1000
    strb r1, [r0, #0x306]
    b .L_174
.L_164:
    add r8, r8, #0x7
    add r6, r6, #0x1
    cmp r6, #0x10
    blt .L_108
.L_174:
    ldr r0, [sp]
    add fp, fp, #0x1
    ldrh r0, [r0, #0xe]
    cmp fp, r0
    blt .L_4c
    add sp, sp, #0x1c
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_022096b0
_LIT1: .word data_ov004_022096b8
_LIT2: .word data_ov004_022939e0
