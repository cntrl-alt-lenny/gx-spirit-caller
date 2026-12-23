; func_ov004_021eba7c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293938
        .extern func_ov004_021e34b0
        .extern func_ov004_021e7744
        .extern func_ov004_021e80e4
        .extern func_ov004_021eb958
        .extern func_ov004_021fe9e4
        .extern func_ov004_021feac4
        .global func_ov004_021eba7c
        .arm
func_ov004_021eba7c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_3c
    bl func_ov004_021e80e4
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
.L_3c:
    bl func_ov004_021e34b0
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_64
    mov r1, #0x1
    mov r2, r1
    mov r0, #0x3
    mov r3, #0x8
    bl func_ov004_021fe9e4
.L_64:
    mov r0, #0x3
    mov r1, #0x0
    mov r2, #0x15
    mov r3, #0x8
    bl func_ov004_021fe9e4
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293938
_LIT1: .word func_ov004_021eb958
