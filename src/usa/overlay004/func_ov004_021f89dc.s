; func_ov004_021f89dc - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0220ae54
        .extern data_ov004_022939d4
        .extern func_02087174
        .extern func_02087de0
        .extern func_02089330
        .extern func_0208a4fc
        .extern func_ov004_021f8918
        .extern func_ov004_021fdb14
        .extern func_ov004_021ff740
        .extern func_ov004_02200900
        .global func_ov004_021f89dc
        .arm
func_ov004_021f89dc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x9c
    mov r1, #0x4
    bl func_ov004_021ff740
    ldr r2, _LIT0
    add r1, sp, #0x0
    str r0, [r2]
    ldr r0, _LIT1
    mov r2, #0x20
    bl func_ov004_021fdb14
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x94]
    bl func_02087174
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r1, [r0, #0x94]
    bl func_02089330
    mov r0, #0x0
    bl func_0208a4fc
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x90
    bl func_02087de0
    mov r0, #0x0
    ldr r1, _LIT2
    mov r2, r0
    mov r3, #0xc8
    bl func_ov004_02200900
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x98]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939d4
_LIT1: .word data_ov004_0220ae54
_LIT2: .word func_ov004_021f8918
