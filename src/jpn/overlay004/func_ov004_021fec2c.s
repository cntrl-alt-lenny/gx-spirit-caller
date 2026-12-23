; func_ov004_021fec2c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_020814b0
        .global func_ov004_021fec2c
        .arm
func_ov004_021fec2c:
    stmdb sp!, {lr}
    sub sp, sp, #0x14
    ldr lr, [sp, #0x18]
    ldr ip, [sp, #0x1c]
    str lr, [sp]
    ldr lr, [sp, #0x20]
    str ip, [sp, #0x4]
    ldr ip, [sp, #0x24]
    str lr, [sp, #0x8]
    add r0, r0, #0x20
    str ip, [sp, #0xc]
    bl func_020814b0
    add sp, sp, #0x14
    ldmia sp!, {pc}
