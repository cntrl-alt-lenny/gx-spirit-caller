; func_ov004_021f4a40 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bf0
        .extern data_ov004_02293bf4
        .extern func_ov004_021e36c4
        .extern func_ov004_021e7958
        .extern func_ov004_021f4880
        .extern func_ov004_021f8b00
        .extern func_ov004_021fec44
        .extern func_ov004_021fed24
        .global func_ov004_021f4a40
        .arm
func_ov004_021f4a40:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x1d]
    cmp r0, #0x1
    bne .L_54
    ldr r0, _LIT1
    ldrb r0, [r0]
    cmp r0, #0x3
    beq .L_50
    bl func_ov004_021f8b00
    ldrb r0, [r0, #0xe7]
    cmp r0, #0xff
    beq .L_54
.L_50:
    bl func_ov004_021e36c4
.L_54:
    mov r1, #0x1
    mov r2, r1
    mov r0, #0x3
    mov r3, #0x8
    bl func_ov004_021fec44
    mov r0, #0x3
    mov r1, #0x0
    mov r2, #0x14
    mov r3, #0x8
    bl func_ov004_021fec44
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bf4
_LIT1: .word data_ov004_02293bf0
_LIT2: .word func_ov004_021f4880
