; func_ov004_021fcd0c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c6c
        .global func_ov004_021fcd0c
        .arm
func_ov004_021fcd0c:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0x4
    mov ip, #0x0
    ldr r4, _LIT0
    mov r5, ip
    mov r2, ip
    mov r0, #0x1
    mov r1, #0xbc
    mov lr, #0x44
.L_24:
    ldr r3, [r4]
    add r6, r3, ip, lsl #0x2
    ldr r6, [r6, #0x208]
    cmp r6, #0x0
    beq .L_d8
    add r6, r3, #0x100
    mla r7, ip, lr, r6
    cmp ip, #0x1
    bne .L_d8
    ldrb r6, [r3, #0xa93]
    cmp r6, #0x1
    bne .L_a8
    ldrh r6, [r7]
    cmp r6, #0x10
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, r6, r7, pc}
    ldr r6, [r3, #0xa94]
    add r6, r6, #0x1
    str r6, [r3, #0xa94]
    ldr r6, [r4]
    ldr r3, [r6, #0xa94]
    ands r3, r3, #0x1
    bne .L_d8
    add r3, r6, #0x200
    ldrh r6, [r3]
    add r6, r6, #0x1
    strh r6, [r3]
    ldr r3, [r4]
    add r3, r3, #0x200
    ldrh r6, [r3]
    cmp r6, #0x24
    strcsh r2, [r3]
    b .L_d8
.L_a8:
    add r3, r3, #0x200
    strh r1, [r3, #0x2]
    ldrh r3, [r7]
    cmp r3, #0xbd
    bne .L_d8
    ldr r3, [r4]
    strb r0, [r3, #0xa93]
    ldr r3, [r4]
    add r3, r3, #0x200
    strh r5, [r3]
    ldr r3, [r4]
    str r5, [r3, #0xa94]
.L_d8:
    add ip, ip, #0x1
    cmp ip, #0x10
    blt .L_24
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_02293c6c
