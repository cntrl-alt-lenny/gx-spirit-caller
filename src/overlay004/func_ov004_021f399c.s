; func_ov004_021f399c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293be4
        .extern func_ov004_021e36c4
        .extern func_ov004_021e7958
        .extern func_ov004_021f38bc
        .extern func_ov004_021fec44
        .extern func_ov004_021fed24
        .global func_ov004_021f399c
        .arm
func_ov004_021f399c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_30
    bl func_ov004_021e36c4
.L_30:
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_54
    mov r1, #0x1
    mov r2, r1
    mov r0, #0x3
    mov r3, #0x8
    bl func_ov004_021fec44
.L_54:
    mov r0, #0x3
    mov r1, #0x0
    mov r2, #0x14
    mov r3, #0x8
    bl func_ov004_021fec44
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293be4
_LIT1: .word func_ov004_021f38bc
