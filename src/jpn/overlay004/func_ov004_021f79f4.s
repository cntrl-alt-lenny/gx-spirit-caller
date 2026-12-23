; func_ov004_021f79f4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939cc
        .extern func_02093b08
        .extern func_ov004_021f77d4
        .extern func_ov004_021f7b88
        .global func_ov004_021f79f4
        .arm
func_ov004_021f79f4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldrh r1, [r0, #0x2]
    cmp r1, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r1, _LIT0
    ldr r1, [r1]
    add r1, r1, #0x1000
    ldrb r1, [r1, #0xe4c]
    cmp r1, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldrh r1, [r0]
    cmp r1, #0x26
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldrh r1, [r0, #0x8]
    cmp r1, #0x4
    beq .L_68
    cmp r1, #0x5
    bne .L_74
    bl func_ov004_021f77d4
    bl func_ov004_021f7b88
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_68:
    bl func_ov004_021f7b88
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_74:
    bl func_02093b08
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939cc
