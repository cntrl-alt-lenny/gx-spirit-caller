; func_ov004_021ea6f0 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .global func_ov004_021ea6f0
        .arm
func_ov004_021ea6f0:
    ldr r1, _LIT0
    ldr ip, _LIT1
    ldrh r0, [r1]
    ldr r3, _LIT2
    ldr r2, _LIT3
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [r1]
    ldrh r0, [ip]
    ldr r1, _LIT4
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [ip]
    ldrh r0, [r3]
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [r3]
    ldrh r0, [r2]
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [r2]
    ldrh r0, [r1]
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [r1]
    bx lr
_LIT0: .word 0x04001008
_LIT1: .word 0x0400100a
_LIT2: .word 0x04000008
_LIT3: .word 0x0400000a
_LIT4: .word 0x0400000c
