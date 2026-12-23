; func_ov004_021e52a8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b1c
        .extern func_ov004_021e4aec
        .extern func_ov004_021f8be8
        .global func_ov004_021e52a8
        .arm
func_ov004_021e52a8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x11d]
    cmp r0, #0x1
    movne r0, #0x1
    moveq r0, #0x0
    bl func_ov004_021e4aec
    mov r0, #0x1
    bl func_ov004_021f8be8
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b1c
