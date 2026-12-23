; func_ov004_021ff544 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .global func_ov004_021ff544
        .arm
func_ov004_021ff544:
    ldr ip, [sp]
    strh r0, [ip]
    strh r1, [ip, #0x2]
    strh r2, [ip, #0x4]
    strh r3, [ip, #0x6]
    bx lr
