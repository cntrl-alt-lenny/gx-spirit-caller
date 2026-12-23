; func_ov004_021f8c3c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220b0b4
        .extern data_ov004_02293c34
        .extern func_0208725c
        .extern func_02087ec8
        .extern func_02089418
        .extern func_0208a5e4
        .extern func_ov004_021f8b78
        .extern func_ov004_021fdd74
        .extern func_ov004_021ff9a0
        .extern func_ov004_02200b60
        .global func_ov004_021f8c3c
        .arm
func_ov004_021f8c3c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x9c
    mov r1, #0x4
    bl func_ov004_021ff9a0
    ldr r2, _LIT0
    add r1, sp, #0x0
    str r0, [r2]
    ldr r0, _LIT1
    mov r2, #0x20
    bl func_ov004_021fdd74
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x94]
    bl func_0208725c
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r1, [r0, #0x94]
    bl func_02089418
    mov r0, #0x0
    bl func_0208a5e4
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x90
    bl func_02087ec8
    mov r0, #0x0
    ldr r1, _LIT2
    mov r2, r0
    mov r3, #0xc8
    bl func_ov004_02200b60
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x98]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c34
_LIT1: .word data_ov004_0220b0b4
_LIT2: .word func_ov004_021f8b78
