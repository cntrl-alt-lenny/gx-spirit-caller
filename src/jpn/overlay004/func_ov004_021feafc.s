; func_ov004_021feafc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a20
        .extern func_0208e2f4
        .extern func_ov004_021ff71c
        .global func_ov004_021feafc
        .arm
func_ov004_021feafc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x18
    mov r1, #0x4
    bl func_ov004_021ff71c
    ldr r2, _LIT0
    mov r1, #0x3f
    str r0, [r2]
    ldr r0, _LIT1
    mov r2, #0x10
    bl func_0208e2f4
    ldr r0, _LIT2
    mov r1, #0x3f
    mov r2, #0x10
    bl func_0208e2f4
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a20
_LIT1: .word 0x04000050
_LIT2: .word 0x04001050
