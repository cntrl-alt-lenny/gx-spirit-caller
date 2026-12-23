; func_ov004_021e6b54 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02209088
        .extern data_ov004_02209090
        .extern data_ov004_02209094
        .extern data_ov004_022090b8
        .extern data_ov004_022090c0
        .extern data_ov004_022090f0
        .extern data_ov004_022097f0
        .extern data_ov004_022938c0
        .extern func_ov004_021f8988
        .extern func_ov004_021ff2b0
        .extern func_ov004_021ff9f0
        .global func_ov004_021e6b54
        .arm
func_ov004_021e6b54:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0xc
    ldr r0, _LIT0
    bl func_ov004_021ff9f0
    cmp r0, #0x0
    addeq sp, sp, #0xc
    ldmeqia sp!, {r4, r5, r6, r7, pc}
    ldr r0, _LIT1
    mvn r1, #0x0
    ldr r0, [r0]
    ldr r7, _LIT2
    strb r1, [r0, #0x61]
    mov r4, #0x0
    ldr r6, _LIT3
    add r5, sp, #0x0
.L_3c:
    mov r0, r7
    mov r1, r6
    mov r2, r5
    bl func_ov004_021ff2b0
    mov r0, r5
    bl func_ov004_021ff9f0
    cmp r0, #0x0
    beq .L_9c
    ldr r0, _LIT1
    ldr r0, [r0]
    ldrb r0, [r0, #0x67]
    cmp r0, #0x0
    bne .L_80
    mov r0, #0x9
    bl func_ov004_021f8988
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_80:
    mov r0, #0x0
    bl func_ov004_021f8988
    ldr r0, _LIT1
    add sp, sp, #0xc
    ldr r0, [r0]
    strb r4, [r0, #0x61]
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_9c:
    add r4, r4, #0x1
    cmp r4, #0xa
    add r7, r7, #0x4
    blt .L_3c
    ldr r7, _LIT4
    mov r4, #0x0
    ldr r6, _LIT5
    add r5, sp, #0x0
.L_bc:
    mov r0, r7
    mov r1, r6
    mov r2, r5
    bl func_ov004_021ff2b0
    mov r0, r5
    bl func_ov004_021ff9f0
    cmp r0, #0x0
    beq .L_144
    cmp r4, #0x0
    bne .L_f8
    ldr r0, _LIT1
    ldr r0, [r0]
    ldrb r0, [r0, #0x66]
    cmp r0, #0x0
    beq .L_114
.L_f8:
    cmp r4, #0x1
    bne .L_124
    ldr r0, _LIT1
    ldr r0, [r0]
    ldrb r0, [r0, #0x68]
    cmp r0, #0x0
    bne .L_124
.L_114:
    mov r0, #0x9
    bl func_ov004_021f8988
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_124:
    mov r0, #0x0
    bl func_ov004_021f8988
    ldr r0, _LIT1
    add r1, r4, #0xa
    ldr r0, [r0]
    add sp, sp, #0xc
    strb r1, [r0, #0x61]
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_144:
    add r4, r4, #0x1
    cmp r4, #0x2
    add r7, r7, #0x4
    blt .L_bc
    ldr r7, _LIT6
    mov r6, #0x0
    ldr r5, _LIT7
    add r4, sp, #0x0
.L_164:
    mov r0, r7
    mov r1, r5
    mov r2, r4
    bl func_ov004_021ff2b0
    mov r0, r4
    bl func_ov004_021ff9f0
    cmp r0, #0x0
    beq .L_1a4
    mov r0, #0x0
    bl func_ov004_021f8988
    ldr r0, _LIT1
    add r1, r6, #0xc
    ldr r0, [r0]
    add sp, sp, #0xc
    strb r1, [r0, #0x61]
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_1a4:
    add r6, r6, #0x1
    cmp r6, #0x2
    add r7, r7, #0x4
    blt .L_164
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_022097f0
_LIT1: .word data_ov004_022938c0
_LIT2: .word data_ov004_022090f0
_LIT3: .word data_ov004_02209088
_LIT4: .word data_ov004_022090b8
_LIT5: .word data_ov004_02209090
_LIT6: .word data_ov004_022090c0
_LIT7: .word data_ov004_02209094
