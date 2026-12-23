; func_ov004_021f61d8 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021e7744
        .extern func_ov004_021f6158
        .extern func_ov004_021fe9e4
        .global func_ov004_021f61d8
        .arm
func_ov004_021f61d8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r1, #0x1
    mov r2, r1
    mov r0, #0x3
    mov r3, #0x8
    bl func_ov004_021fe9e4
    mov r0, #0x3
    mov r1, #0x0
    mov r2, #0x15
    mov r3, #0x8
    bl func_ov004_021fe9e4
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f6158
