; func_ov004_021f67b0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939b8
        .extern func_ov004_021e3424
        .extern func_ov004_021e7744
        .extern func_ov004_021f68f4
        .extern func_ov004_021f6b80
        .extern func_ov004_021f6c50
        .extern func_ov004_021f8988
        .extern func_ov004_021f9ae0
        .extern func_ov004_021fa5bc
        .global func_ov004_021f67b0
        .arm
func_ov004_021f67b0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fa5bc
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x1
    bne .L_38
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_38:
    mov r0, #0xb
    bl func_ov004_021f8988
    bl func_ov004_021e3424
    ldr r1, _LIT0
    mov r2, #0x0
    ldr r0, _LIT2
    strb r2, [r1]
    bl func_ov004_021f9ae0
    ldr r0, _LIT3
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939b8
_LIT1: .word func_ov004_021f6b80
_LIT2: .word func_ov004_021f68f4
_LIT3: .word func_ov004_021f6c50
