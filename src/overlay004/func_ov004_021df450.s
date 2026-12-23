; func_ov004_021df450 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021dfd6c
        .extern func_ov004_021dfdc8
        .extern func_ov004_021dfe48
        .global func_ov004_021df450
        .thumb
func_ov004_021df450:
    push {r4, r5, r6, lr}
    sub sp, #0x58
    add r5, r0, #0x0
    add r4, r1, #0x0
    add r6, r2, #0x0
    add r0, sp, #0x0
    bl func_ov004_021dfe48
    add r0, sp, #0x0
    add r1, r4, #0x0
    add r2, r6, #0x0
    bl func_ov004_021dfdc8
    add r0, r5, #0x0
    add r1, sp, #0x0
    bl func_ov004_021dfd6c
    add sp, #0x58
    pop {r4, r5, r6}
    pop {r3}
    bx r3
