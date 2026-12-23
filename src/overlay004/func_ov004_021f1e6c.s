; func_ov004_021f1e6c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bd4
        .extern func_ov004_021f1728
        .extern func_ov004_021f8ad8
        .extern func_ov004_021f8aec
        .extern func_ov004_021f8b00
        .global func_ov004_021f1e6c
        .arm
func_ov004_021f1e6c:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r4, r0
    bl func_ov004_021f8b00
    ldrb r1, [r0, #0xf5]
    cmp r1, r4
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    cmp r4, #0x0
    beq .L_44
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x43]
    cmp r0, #0x0
    movne r5, #0x1
    moveq r5, #0x0
    b .L_58
.L_44:
    ldr r1, _LIT0
    ldrb r2, [r0, #0xf6]
    ldr r0, [r1]
    mov r5, #0x0
    strb r2, [r0, #0x43]
.L_58:
    mov r0, r4
    bl func_ov004_021f8aec
    mov r0, r5
    bl func_ov004_021f8ad8
    bl func_ov004_021f1728
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293bd4
