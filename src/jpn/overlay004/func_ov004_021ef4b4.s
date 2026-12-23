; func_ov004_021ef4b4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0229395c
        .extern func_ov004_021e7060
        .extern func_ov004_021e7074
        .extern func_ov004_021e7088
        .extern func_ov004_021e70ec
        .extern func_ov004_021e7744
        .extern func_ov004_021ef090
        .extern func_ov004_021ef488
        .extern func_ov004_021f8988
        .extern func_ov004_021feac4
        .global func_ov004_021ef4b4
        .arm
func_ov004_021ef4b4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e70ec
    mov r0, #0x14
    bl func_ov004_021f8988
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x14]
    cmp r0, #0x0
    bne .L_64
    mov r0, #0x0
    bl func_ov004_021e7088
    mov r0, #0x0
    bl func_ov004_021e7060
    b .L_84
.L_64:
    mov r0, #0x1a
    bl func_ov004_021ef090
    cmp r0, #0x0
    beq .L_7c
    mov r0, #0x0
    bl func_ov004_021e7074
.L_7c:
    mov r0, #0x0
    bl func_ov004_021e7060
.L_84:
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0229395c
_LIT1: .word func_ov004_021ef488
