; func_ov004_021e8784 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02209194
        .extern data_ov004_02293900
        .extern data_ov004_02293904
        .extern func_ov004_021f6f18
        .global func_ov004_021e8784
        .arm
func_ov004_021e8784:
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
    bl func_ov004_021f6f18
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02209194
_LIT1: .word data_ov004_02293900
_LIT2: .word data_ov004_02293904
