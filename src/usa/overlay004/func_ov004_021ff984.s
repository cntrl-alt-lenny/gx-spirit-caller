; func_ov004_021ff984 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a34
        .global func_ov004_021ff984
        .arm
func_ov004_021ff984:
    ldr r1, _LIT0
    ldr r3, [r1]
    ldrb r1, [r3, #0x38]
    mov r1, r1, lsl #0x1d
    movs r1, r1, lsr #0x1f
    moveq r0, #0x0
    bxeq lr
    ldrh r2, [r3, #0x28]
    ldrh r1, [r0]
    cmp r1, r2
    movhi r0, #0x0
    bxhi lr
    ldrh r1, [r0, #0x4]
    cmp r1, r2
    movcc r0, #0x0
    bxcc lr
    ldrh r2, [r3, #0x2a]
    ldrh r1, [r0, #0x2]
    cmp r1, r2
    movhi r0, #0x0
    bxhi lr
    ldrh r0, [r0, #0x6]
    cmp r0, r2
    movcs r0, #0x1
    movcc r0, #0x0
    bx lr
_LIT0: .word data_ov004_02293a34
