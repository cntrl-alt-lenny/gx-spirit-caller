; func_ov004_021f731c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939c8
        .global func_ov004_021f731c
        .arm
func_ov004_021f731c:
    ldr r1, _LIT0
    cmp r0, #0x2
    ldr r1, [r1]
    strb r0, [r1, #0x1c]
    ldr r0, _LIT0
    moveq r1, #0x4
    ldr r0, [r0]
    movne r1, #0x6
    strb r1, [r0, #0x1d]
    bx lr
_LIT0: .word data_ov004_022939c8
