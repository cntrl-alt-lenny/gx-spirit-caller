; func_ov004_021f4ad8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bf4
        .extern func_ov004_021e3620
        .extern func_ov004_021e7958
        .extern func_ov004_021f4a40
        .extern func_ov004_021f92a4
        .extern func_ov004_021feaa8
        .global func_ov004_021f4ad8
        .arm
func_ov004_021f4ad8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x1d]
    cmp r0, #0x2
    bne .L_20
    bl func_ov004_021f92a4
.L_20:
    bl func_ov004_021e3620
    mov r0, #0x8
    bl func_ov004_021feaa8
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bf4
_LIT1: .word func_ov004_021f4a40
