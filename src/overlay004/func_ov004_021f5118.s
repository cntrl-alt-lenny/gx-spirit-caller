; func_ov004_021f5118 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022097a4
        .extern data_ov004_02293bfc
        .extern data_ov004_02293c04
        .extern func_ov004_021f7178
        .global func_ov004_021f5118
        .arm
func_ov004_021f5118:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldr r0, _LIT0
    ldr r1, _LIT1
    ldrb lr, [r0]
    ldrb ip, [r0, #0x1]
    ldrb r3, [r0, #0x2]
    ldrb r2, [r0, #0x3]
    ldr r0, _LIT2
    ldrsb r1, [r1]
    add r4, sp, #0x0
    strb lr, [sp]
    strb ip, [sp, #0x1]
    strb r3, [sp, #0x2]
    strb r2, [sp, #0x3]
    ldrb r1, [r4, r1]
    ldr r0, [r0]
    mov r2, r1
    bl func_ov004_021f7178
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022097a4
_LIT1: .word data_ov004_02293bfc
_LIT2: .word data_ov004_02293c04
