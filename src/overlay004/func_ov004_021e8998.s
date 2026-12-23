; func_ov004_021e8998 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022093f4
        .extern data_ov004_02293b60
        .extern data_ov004_02293b64
        .extern func_ov004_021f7178
        .global func_ov004_021e8998
        .arm
func_ov004_021e8998:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldrb r3, [r1]
    ldrb r2, [r1, #0x1]
    ldrb r1, [r0]
    add ip, sp, #0x0
    ldr r0, _LIT2
    strb r3, [sp]
    strb r2, [sp, #0x1]
    ldrb r1, [ip, r1]
    ldr r0, [r0]
    mov r2, r1
    bl func_ov004_021f7178
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022093f4
_LIT1: .word data_ov004_02293b60
_LIT2: .word data_ov004_02293b64
