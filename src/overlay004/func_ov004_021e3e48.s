; func_ov004_021e3e48 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e3e68
        .extern func_ov004_021f8b00
        .global func_ov004_021e3e48
        .arm
func_ov004_021e3e48:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f8b00
    ldrb r0, [r0, #0xf4]
    add r0, r0, #0x5
    bl func_ov004_021e3e68
    add sp, sp, #0x4
    ldmia sp!, {pc}
