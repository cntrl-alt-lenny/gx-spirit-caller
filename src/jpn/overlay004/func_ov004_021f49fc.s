; func_ov004_021f49fc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022094d4
        .extern data_ov004_02293990
        .extern func_ov004_021e347c
        .extern func_ov004_021f4378
        .extern func_ov004_021f4598
        .extern func_ov004_021ff9f0
        .extern func_ov004_021ffaec
        .extern func_ov004_021ffb10
        .global func_ov004_021f49fc
        .arm
func_ov004_021f49fc:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r4, _LIT0
    mov r5, #0x0
.L_10:
    mov r0, r4
    bl func_ov004_021ff9f0
    cmp r0, #0x0
    beq .L_3c
    mov r0, #0x1
    bl func_ov004_021e347c
    ldr r0, _LIT1
    strb r5, [r0]
    bl func_ov004_021f4598
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_3c:
    add r5, r5, #0x1
    cmp r5, #0x7
    add r4, r4, #0x8
    bcc .L_10
    mov r0, #0x1
    bl func_ov004_021ffb10
    cmp r0, #0x0
    beq .L_6c
    mov r0, #0x1
    bl func_ov004_021e347c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_6c:
    mov r0, #0x2
    bl func_ov004_021ffb10
    cmp r0, #0x0
    beq .L_8c
    mov r0, #0x0
    bl func_ov004_021e347c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_8c:
    mov r0, #0x40
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_ac
    mov r0, #0x1
    bl func_ov004_021f4378
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_ac:
    mov r0, #0x80
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_cc
    mov r0, #0x3
    bl func_ov004_021f4378
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_cc:
    mov r0, #0x20
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_ec
    mov r0, #0x0
    bl func_ov004_021f4378
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_ec:
    mov r0, #0x10
    bl func_ov004_021ffaec
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    mov r0, #0x2
    bl func_ov004_021f4378
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_022094d4
_LIT1: .word data_ov004_02293990
