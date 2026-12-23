; func_ov004_021f908c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939dc
        .extern func_ov004_0220084c
        .global func_ov004_021f908c
        .arm
func_ov004_021f908c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r1, r0
    mov r0, #0x0
    bl func_ov004_0220084c
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    str r1, [r0, #0x14]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939dc
