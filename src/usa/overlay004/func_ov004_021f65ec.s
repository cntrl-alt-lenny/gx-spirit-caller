; func_ov004_021f65ec - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e3874
        .extern func_ov004_021e7744
        .extern func_ov004_021f65b8
        .extern func_ov004_021feac4
        .global func_ov004_021f65ec
        .arm
func_ov004_021f65ec:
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
    mov r0, #0x6
    bl func_ov004_021e3874
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f65b8
