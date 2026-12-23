; func_ov004_021f7f48 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c2c
        .extern func_ov004_021ff97c
        .global func_ov004_021f7f48
        .arm
func_ov004_021f7f48:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT1
    mov r1, #0x20
    bl func_ov004_021ff97c
    ldr r1, _LIT0
    str r0, [r1]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c2c
_LIT1: .word 0x00001e60
