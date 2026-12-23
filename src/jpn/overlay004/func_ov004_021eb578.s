; func_ov004_021eb578 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293930
        .extern data_ov004_02293934
        .extern func_ov004_021e7744
        .extern func_ov004_021e80c0
        .extern func_ov004_021e813c
        .extern func_ov004_021eb490
        .extern func_ov004_021feac4
        .global func_ov004_021eb578
        .arm
func_ov004_021eb578:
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
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_58
    ldr r0, _LIT1
    ldrb r0, [r0]
    cmp r0, #0x1
    bne .L_58
    bl func_ov004_021e80c0
    b .L_5c
.L_58:
    bl func_ov004_021e813c
.L_5c:
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293930
_LIT1: .word data_ov004_02293934
_LIT2: .word func_ov004_021eb490
