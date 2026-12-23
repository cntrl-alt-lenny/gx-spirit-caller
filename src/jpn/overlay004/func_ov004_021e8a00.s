; func_ov004_021e8a00 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02209198
        .extern data_ov004_022091a8
        .extern data_ov004_022091aa
        .extern data_ov004_022091ac
        .extern data_ov004_022091ae
        .extern data_ov004_02293900
        .extern func_ov004_021e347c
        .extern func_ov004_021e39e4
        .extern func_ov004_021e87d4
        .extern func_ov004_021ff9f0
        .extern func_ov004_021ffaec
        .extern func_ov004_021ffb10
        .global func_ov004_021e8a00
        .arm
func_ov004_021e8a00:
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
    cmp r5, #0x2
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
    bl func_ov004_021e87d4
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_d4:
    mov r0, #0x80
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_f4
    mov r0, #0x3
    bl func_ov004_021e87d4
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_f4:
    mov r0, #0x20
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_114
    mov r0, #0x0
    bl func_ov004_021e87d4
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_114:
    mov r0, #0x10
    bl func_ov004_021ffaec
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    mov r0, #0x2
    bl func_ov004_021e87d4
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02209198
_LIT1: .word data_ov004_02293900
_LIT2: .word data_ov004_022091a8
_LIT3: .word data_ov004_022091ac
_LIT4: .word data_ov004_022091aa
_LIT5: .word data_ov004_022091ae
