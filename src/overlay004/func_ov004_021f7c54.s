; func_ov004_021f7c54 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c2c
        .extern func_02093bfc
        .extern func_ov004_021f7a34
        .extern func_ov004_021f7de8
        .global func_ov004_021f7c54
        .arm
func_ov004_021f7c54:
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
    bl func_ov004_021f7a34
    bl func_ov004_021f7de8
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_68:
    bl func_ov004_021f7de8
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_74:
    bl func_02093bfc
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c2c
