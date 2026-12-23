; func_ov004_021f3388 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_02091768
        .extern func_ov004_021f30ac
        .extern func_ov004_021f3304
        .extern func_ov004_021f333c
        .extern func_ov004_021f3340
        .global func_ov004_021f3388
        .arm
func_ov004_021f3388:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0xa
    bl func_02091768
    bl func_ov004_021f30ac
    bl func_ov004_021f3340
    bl func_ov004_021f333c
    bl func_ov004_021f3304
    add sp, sp, #0x4
    ldmia sp!, {pc}
