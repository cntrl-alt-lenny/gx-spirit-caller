; func_ov004_021ff2b0 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .global func_ov004_021ff2b0
        .arm
func_ov004_021ff2b0:
    ldrh r3, [r0]
    strh r3, [r2]
    ldrh r3, [r0, #0x2]
    strh r3, [r2, #0x2]
    ldrh ip, [r0]
    ldrh r3, [r1]
    add r3, ip, r3
    strh r3, [r2, #0x4]
    ldrh r3, [r0, #0x2]
    ldrh r0, [r1, #0x2]
    add r0, r3, r0
    strh r0, [r2, #0x6]
    bx lr
