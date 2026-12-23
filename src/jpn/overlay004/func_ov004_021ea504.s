; func_ov004_021ea504 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_02093720
        .extern func_0209ad68
        .extern func_ov004_021feac4
        .global func_ov004_021ea504
        .arm
func_ov004_021ea504:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x1000000
    bl func_02093720
    bl func_0209ad68
    add sp, sp, #0x4
    ldmia sp!, {pc}
