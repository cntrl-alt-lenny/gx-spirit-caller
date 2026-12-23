; func_ov004_021ee524 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220ac4c
        .extern data_ov004_02293bb8
        .extern func_0208ff1c
        .extern func_ov004_021e37f0
        .extern func_ov004_021e3b10
        .extern func_ov004_021e78e0
        .extern func_ov004_021e7908
        .extern func_ov004_021e7944
        .extern func_ov004_021e7958
        .extern func_ov004_021edf74
        .extern func_ov004_021f26e8
        .extern func_ov004_021f6318
        .extern func_ov004_021feff8
        .extern func_ov004_021ff834
        .extern func_ov004_021ff92c
        .extern func_ov004_02200310
        .global func_ov004_021ee524
        .arm
func_ov004_021ee524:
    stmdb sp!, {lr}
    sub sp, sp, #0xc
    bl func_ov004_021e37f0
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x4]
    bl func_ov004_02200310
    mov r0, #0x0
    bl func_ov004_021feff8
    ldr r0, _LIT1
    ldr r1, _LIT2
    bl func_ov004_021e3b10
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff834
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff834
    add r0, sp, #0x0
    add r1, sp, #0x4
    bl func_ov004_021e78e0
    ldr r0, [sp, #0x4]
    cmp r0, #0x0
    bne .L_84
    mov r0, #0x2
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r1, [sp]
    mov r0, #0x0
    bl func_ov004_021e7908
    ldr r0, _LIT3
    bl func_ov004_021e7958
    b .L_dc
.L_84:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x2a]
    cmp r0, #0x0
    bne .L_bc
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7944
    mov r0, #0x1
    mov r1, #0x0
    bl func_ov004_021e7908
    ldr r0, _LIT4
    bl func_ov004_021e7958
    b .L_dc
.L_bc:
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e7944
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7908
    ldr r0, _LIT5
    bl func_ov004_021e7958
.L_dc:
    ldr r0, _LIT0
    bl func_ov004_021ff92c
    add sp, sp, #0xc
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bb8
_LIT1: .word data_ov004_0220ac4c
_LIT2: .word func_0208ff1c
_LIT3: .word func_ov004_021f26e8
_LIT4: .word func_ov004_021edf74
_LIT5: .word func_ov004_021f6318
