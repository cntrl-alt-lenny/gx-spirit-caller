; func_ov004_021fefd0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_02081648
        .global func_ov004_021fefd0
        .arm
func_ov004_021fefd0:
    stmdb sp!, {lr}
    sub sp, sp, #0xc
    ldr lr, [sp, #0x10]
    ldr ip, [sp, #0x14]
    str lr, [sp]
    add r0, r0, #0x20
    str ip, [sp, #0x4]
    bl func_02081648
    add sp, sp, #0xc
    ldmia sp!, {pc}
