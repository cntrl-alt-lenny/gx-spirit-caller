; func_ov004_021fb64c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939e8
        .extern func_ov004_021fca58
        .global func_ov004_021fb64c
        .arm
func_ov004_021fb64c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r2, _LIT0
    ldr r1, _LIT1
    str r0, [r2]
    add r0, r0, r1
    bl func_ov004_021fca58
    ldr r1, _LIT0
    mov r2, #0x0
    ldr r0, [r1]
    add r0, r0, #0x1b000
    str r2, [r0, #0x140]
    ldr r0, [r1]
    add r0, r0, #0x1b000
    str r2, [r0, #0x144]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939e8
_LIT1: .word 0x0001b160
