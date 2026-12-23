; func_ov004_021e3c34 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e3c54
        .extern func_ov004_021f88a0
        .global func_ov004_021e3c34
        .arm
func_ov004_021e3c34:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f88a0
    ldrb r0, [r0, #0xf4]
    add r0, r0, #0x5
    bl func_ov004_021e3c54
    add sp, sp, #0x4
    ldmia sp!, {pc}
