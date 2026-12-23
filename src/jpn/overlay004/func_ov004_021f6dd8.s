; func_ov004_021f6dd8 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939b8
        .extern func_020938b0
        .extern func_02094398
        .extern func_020943b0
        .extern func_ov004_021e2e1c
        .extern func_ov004_021e3730
        .extern func_ov004_021e38ac
        .extern func_ov004_021e3c54
        .extern func_ov004_021e7744
        .extern func_ov004_021f68f4
        .extern func_ov004_021f6cd8
        .extern func_ov004_021f6d14
        .extern func_ov004_021f8988
        .extern func_ov004_021f9c30
        .global func_ov004_021f6dd8
        .arm
func_ov004_021f6dd8:
    stmdb sp!, {lr}
    sub sp, sp, #0x6c
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f6d14
    mov r0, #0x8
    bl func_ov004_021e3c54
    mov r0, #0x2
    bl func_ov004_021e38ac
    add r0, sp, #0x16
    bl func_020938b0
    add r1, sp, #0x0
    mov r0, #0x0
    mov r2, #0x16
    bl func_02094398
    ldrh r2, [sp, #0x2e]
    add r0, sp, #0x1a
    add r1, sp, #0x0
    mov r2, r2, lsl #0x1
    bl func_020943b0
    add r0, sp, #0x0
    mov r1, #0x28
    bl func_ov004_021e3730
    mov r0, #0x0
    bl func_ov004_021e2e1c
    ldr r0, _LIT1
    bl func_ov004_021f9c30
    mov r0, #0xb
    bl func_ov004_021f8988
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0x6c
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939b8
_LIT1: .word func_ov004_021f68f4
_LIT2: .word func_ov004_021f6cd8
