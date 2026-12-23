; func_ov004_021f3d7c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293be8
        .extern func_ov004_021e2ff0
        .extern func_ov004_021e3650
        .extern func_ov004_021e37f0
        .extern func_ov004_021e7908
        .extern func_ov004_021e7944
        .extern func_ov004_021e7958
        .extern func_ov004_021edf74
        .extern func_ov004_021f5860
        .extern func_ov004_021f7d38
        .extern func_ov004_021f7f0c
        .extern func_ov004_021f85c0
        .extern func_ov004_021f8b00
        .extern func_ov004_021fed24
        .extern func_ov004_021feff8
        .extern func_ov004_021ff834
        .global func_ov004_021f3d7c
        .arm
func_ov004_021f3d7c:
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
    bl func_ov004_021e3650
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
.L_40:
    bl func_ov004_021f7d38
    cmp r0, #0x0
    beq .L_40
    bl func_ov004_021e2ff0
    mov r0, #0x0
    bl func_ov004_021feff8
    bl func_ov004_021e37f0
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff834
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff834
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x1
    beq .L_b0
    bl func_ov004_021f7f0c
    bl func_ov004_021f8b00
    ldrb r0, [r0, #0xf4]
    bl func_ov004_021f85c0
    mov r0, #0x2
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_b0:
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7944
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e7908
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293be8
_LIT1: .word func_ov004_021f5860
_LIT2: .word func_ov004_021edf74
