; func_ov004_021feac4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a20
        .global func_ov004_021feac4
        .arm
func_ov004_021feac4:
    cmp r0, #0x1
    ldreq r0, _LIT0
    ldreq r0, [r0]
    ldrne r0, _LIT0
    ldrne r0, [r0]
    addne r0, r0, #0xc
    ldrb r0, [r0, #0x9]
    bx lr
_LIT0: .word data_ov004_02293a20
