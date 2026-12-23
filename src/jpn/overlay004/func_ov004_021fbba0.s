; func_ov004_021fbba0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_02093b08
        .extern func_ov004_021fc9d0
        .global func_ov004_021fbba0
        .arm
func_ov004_021fbba0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldrh r0, [r0, #0x2]
    cmp r0, #0x8
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021fc9d0
    bl func_02093b08
    add sp, sp, #0x4
    ldmia sp!, {pc}
