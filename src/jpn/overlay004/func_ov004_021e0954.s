; func_ov004_021e0954 - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .global func_ov004_021e0954
        .thumb
func_ov004_021e0954:
    push {r4}
    sub sp, #0x4
    ldrb r4, [r0]
    ldrb r3, [r1]
    eor r4, r3
    strb r4, [r2]
    ldrb r4, [r0, #0x1]
    ldrb r3, [r1, #0x1]
    eor r4, r3
    strb r4, [r2, #0x1]
    ldrb r4, [r0, #0x2]
    ldrb r3, [r1, #0x2]
    eor r4, r3
    strb r4, [r2, #0x2]
    ldrb r4, [r0, #0x3]
    ldrb r3, [r1, #0x3]
    eor r4, r3
    strb r4, [r2, #0x3]
    ldrb r4, [r0, #0x4]
    ldrb r3, [r1, #0x4]
    eor r4, r3
    strb r4, [r2, #0x4]
    ldrb r4, [r0, #0x5]
    ldrb r3, [r1, #0x5]
    eor r4, r3
    strb r4, [r2, #0x5]
    ldrb r4, [r0, #0x6]
    ldrb r3, [r1, #0x6]
    eor r4, r3
    strb r4, [r2, #0x6]
    ldrb r3, [r0, #0x7]
    ldrb r0, [r1, #0x7]
    eor r3, r0
    strb r3, [r2, #0x7]
    add sp, #0x4
    pop {r4}
    bx lr
