; func_ov004_021f38c4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021e3874
        .extern func_ov004_021e7744
        .extern func_ov004_021e8394
        .extern func_ov004_021f3890
        .extern func_ov004_021feac4
        .global func_ov004_021f38c4
        .arm
func_ov004_021f38c4:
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
    bl func_ov004_021e8394
    mov r0, #0x1
    bl func_ov004_021e3874
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f3890
