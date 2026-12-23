; func_ov004_021e3ed8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220a5f0
        .extern data_ov004_0220a640
        .extern data_ov004_02293b14
        .extern func_0208f8b8
        .extern func_0208fbf8
        .extern func_ov004_021e3b10
        .extern func_ov004_021e78b8
        .extern func_ov004_021ff9a0
        .global func_ov004_021e3ed8
        .arm
func_ov004_021e3ed8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0xc0
    mov r1, #0x4
    bl func_ov004_021ff9a0
    ldr r2, _LIT0
    ldr r1, _LIT1
    str r0, [r2]
    ldr r0, _LIT2
    bl func_ov004_021e3b10
    bl func_ov004_021e78b8
    cmp r0, #0x0
    beq .L_44
    cmp r0, #0x1
    beq .L_5c
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_44:
    ldr r0, _LIT3
    ldr r1, _LIT4
    ldr r0, [r0]
    bl func_ov004_021e3b10
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_5c:
    ldr r0, _LIT3
    ldr r1, _LIT4
    ldr r0, [r0, #0x4]
    bl func_ov004_021e3b10
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b14
_LIT1: .word func_0208f8b8
_LIT2: .word data_ov004_0220a640
_LIT3: .word data_ov004_0220a5f0
_LIT4: .word func_0208fbf8
