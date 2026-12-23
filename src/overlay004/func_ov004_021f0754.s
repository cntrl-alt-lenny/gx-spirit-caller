; func_ov004_021f0754 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209620
        .extern data_ov004_02293bc4
        .extern data_ov004_02293bcc
        .extern func_ov004_021f085c
        .extern func_ov004_021f0b90
        .global func_ov004_021f0754
        .arm
func_ov004_021f0754:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    ldr r2, _LIT1
    strb r0, [r1]
    ldrb r0, [r2, r0]
    bl func_ov004_021f0b90
    ldr r1, _LIT2
    strb r0, [r1]
    bl func_ov004_021f085c
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bc4
_LIT1: .word data_ov004_02209620
_LIT2: .word data_ov004_02293bcc
