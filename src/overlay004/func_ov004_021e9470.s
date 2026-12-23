; func_ov004_021e9470 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_02093814
        .extern func_0209ae5c
        .extern func_ov004_021fed24
        .global func_ov004_021e9470
        .arm
func_ov004_021e9470:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x1000000
    bl func_02093814
    bl func_0209ae5c
    add sp, sp, #0x4
    ldmia sp!, {pc}
