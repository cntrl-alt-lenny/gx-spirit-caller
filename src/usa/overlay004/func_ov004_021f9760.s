; func_ov004_021f9760 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022096b8
        .extern data_ov004_022939e0
        .extern func_020927e4
        .extern func_020a734c
        .global func_ov004_021f9760
        .arm
func_ov004_021f9760:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0xc
    ldr r1, _LIT0
    mov r4, r0
    ldr r2, [r1]
    add r1, r2, #0x1000
    ldrb r0, [r1, #0xb85]
    cmp r0, #0x0
    beq .L_40
    ldr r1, [r1, #0x370]
    cmp r1, #0x0
    addeq sp, sp, #0xc
    ldmeqia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
    blx r1
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
.L_40:
    add r0, r2, #0xf00
    mov r1, #0x400
    bl func_020927e4
    ldrh fp, [r4, #0xe]
    mov sl, #0x0
    cmp fp, #0x0
    addle sp, sp, #0xc
    ldmleia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
    ldr r0, _LIT0
    ldr r7, [r0]
    str sl, [sp, #0x4]
    mov r5, #0x6
    mov r0, #0x8
    str r0, [sp]
.L_78:
    add r0, r4, sl, lsl #0x2
    ldr r6, [r0, #0x10]
    ldr r1, _LIT1
    ldr r2, [sp]
    add r0, r6, #0xc
    bl func_020a734c
    cmp r0, #0x0
    bne .L_11c
    ldrb r0, [r6, #0x15]
    ands r0, r0, #0x1
    beq .L_11c
    ldr r9, [sp, #0x4]
    add r8, r7, #0x1300
    add r6, r6, #0x4
.L_b0:
    mov r0, r6
    mov r1, r8
    mov r2, r5
    bl func_020a734c
    cmp r0, #0x0
    bne .L_10c
    mov r0, #0x7
    mla r0, r9, r0, r7
    add r0, r0, #0x1000
    ldrb r0, [r0, #0x306]
    cmp r0, #0x0
    bne .L_11c
    add r0, r7, #0x1000
    ldr r1, [r0, #0x370]
    cmp r1, #0x0
    moveq r1, #0x1
    streqb r1, [r0, #0xb85]
    addeq sp, sp, #0xc
    ldmeqia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
    mov r0, #0x1
    blx r1
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
.L_10c:
    add r9, r9, #0x1
    cmp r9, #0x10
    add r8, r8, #0x7
    blt .L_b0
.L_11c:
    add sl, sl, #0x1
    cmp sl, fp
    blt .L_78
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_022939e0
_LIT1: .word data_ov004_022096b8
