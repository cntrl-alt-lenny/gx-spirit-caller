; func_ov004_021ef714 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bbc
        .extern func_ov004_021e7274
        .extern func_ov004_021e7288
        .extern func_ov004_021e729c
        .extern func_ov004_021e7300
        .extern func_ov004_021e7958
        .extern func_ov004_021ef2f0
        .extern func_ov004_021ef6e8
        .extern func_ov004_021f8be8
        .extern func_ov004_021fed24
        .global func_ov004_021ef714
        .arm
func_ov004_021ef714:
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
    bl func_ov004_021e7300
    mov r0, #0x14
    bl func_ov004_021f8be8
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x14]
    cmp r0, #0x0
    bne .L_64
    mov r0, #0x0
    bl func_ov004_021e729c
    mov r0, #0x0
    bl func_ov004_021e7274
    b .L_84
.L_64:
    mov r0, #0x1a
    bl func_ov004_021ef2f0
    cmp r0, #0x0
    beq .L_7c
    mov r0, #0x0
    bl func_ov004_021e7288
.L_7c:
    mov r0, #0x0
    bl func_ov004_021e7274
.L_84:
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bbc
_LIT1: .word func_ov004_021ef6e8
