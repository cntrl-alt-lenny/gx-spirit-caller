; func_ov004_021e9d8c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02209218
        .extern data_ov004_02209230
        .extern data_ov004_02209232
        .extern data_ov004_02209234
        .extern data_ov004_02209236
        .extern data_ov004_0229390c
        .extern func_ov004_021e347c
        .extern func_ov004_021e39e4
        .extern func_ov004_021e9a64
        .extern func_ov004_021ff9f0
        .extern func_ov004_021ffaec
        .extern func_ov004_021ffb10
        .global func_ov004_021e9d8c
        .arm
func_ov004_021e9d8c:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r4, _LIT0
    mov r5, #0x0
.L_10:
    mov r0, r4
    bl func_ov004_021ff9f0
    cmp r0, #0x0
    beq .L_64
    mov r0, #0x1
    bl func_ov004_021e347c
    ldr r0, _LIT1
    ldr ip, _LIT2
    strb r5, [r0]
    ldrb r0, [r0]
    ldr r1, _LIT3
    ldr r2, _LIT4
    mov lr, r0, lsl #0x3
    ldr r3, _LIT5
    ldrh r0, [ip, lr]
    ldrh r1, [r1, lr]
    ldrh r2, [r2, lr]
    ldrh r3, [r3, lr]
    bl func_ov004_021e39e4
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_64:
    add r5, r5, #0x1
    cmp r5, #0x3
    add r4, r4, #0x8
    bcc .L_10
    mov r0, #0x1
    bl func_ov004_021ffb10
    cmp r0, #0x0
    beq .L_94
    mov r0, #0x1
    bl func_ov004_021e347c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_94:
    mov r0, #0x2
    bl func_ov004_021ffb10
    cmp r0, #0x0
    beq .L_b4
    mov r0, #0x0
    bl func_ov004_021e347c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_b4:
    mov r0, #0x40
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_d4
    mov r0, #0x1
    bl func_ov004_021e9a64
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_d4:
    mov r0, #0x80
    bl func_ov004_021ffaec
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    mov r0, #0x3
    bl func_ov004_021e9a64
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02209218
_LIT1: .word data_ov004_0229390c
_LIT2: .word data_ov004_02209230
_LIT3: .word data_ov004_02209234
_LIT4: .word data_ov004_02209232
_LIT5: .word data_ov004_02209236
