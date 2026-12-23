; func_ov004_021ee96c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bb8
        .extern func_ov004_021e5b80
        .extern func_ov004_021e5b94
        .extern func_ov004_021e5bf8
        .extern func_ov004_021e7958
        .extern func_ov004_021ee940
        .extern func_ov004_021f8be8
        .extern func_ov004_021fed24
        .global func_ov004_021ee96c
        .arm
func_ov004_021ee96c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e5bf8
    mov r0, #0x14
    bl func_ov004_021f8be8
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x29]
    cmp r0, #0x0
    bne .L_58
    mov r0, #0x0
    bl func_ov004_021e5b94
.L_58:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x29]
    cmp r0, #0x20
    bne .L_74
    mov r0, #0x0
    bl func_ov004_021e5b80
.L_74:
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bb8
_LIT1: .word func_ov004_021ee940
