; func_ov004_021f3f20 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e3690
        .extern func_ov004_021f8b84
        .extern func_ov004_021ffd70
        .global func_ov004_021f3f20
        .arm
func_ov004_021f3f20:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x2
    bl func_ov004_021ffd70
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    bl func_ov004_021f8b84
    mov r0, #0x0
    bl func_ov004_021e3690
    add sp, sp, #0x4
    ldmia sp!, {pc}
