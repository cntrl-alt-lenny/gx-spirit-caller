; func_ov004_021df23c - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021dfb58
        .extern func_ov004_021dfbb4
        .extern func_ov004_021dfc34
        .global func_ov004_021df23c
        .thumb
func_ov004_021df23c:
    push {r4, r5, r6, lr}
    sub sp, #0x58
    add r5, r0, #0x0
    add r4, r1, #0x0
    add r6, r2, #0x0
    add r0, sp, #0x0
    bl func_ov004_021dfc34
    add r0, sp, #0x0
    add r1, r4, #0x0
    add r2, r6, #0x0
    bl func_ov004_021dfbb4
    add r0, r5, #0x0
    add r1, sp, #0x0
    bl func_ov004_021dfb58
    add sp, #0x58
    pop {r4, r5, r6}
    pop {r3}
    bx r3
