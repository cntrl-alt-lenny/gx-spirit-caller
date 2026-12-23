; func_ov004_021f5e78 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e37f0
        .extern func_ov004_021e78e0
        .extern func_ov004_021e7908
        .extern func_ov004_021e7944
        .extern func_ov004_021e7958
        .extern func_ov004_021e8f50
        .extern func_ov004_021f26e8
        .extern func_ov004_021f8d70
        .extern func_ov004_021fed24
        .extern func_ov004_021feff8
        .extern func_ov004_021ff834
        .global func_ov004_021f5e78
        .arm
func_ov004_021f5e78:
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
    bl func_ov004_021f8d70
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021feff8
    bl func_ov004_021e37f0
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff834
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff834
    mov r0, #0x2
    mov r1, #0x1
    bl func_ov004_021e7944
    add r1, sp, #0x0
    mov r0, #0x0
    bl func_ov004_021e78e0
    ldr r0, [sp]
    cmp r0, #0x0
    bne .L_a4
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e7908
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_a4:
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f26e8
_LIT1: .word func_ov004_021e8f50
