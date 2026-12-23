; func_ov004_021e92a0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021e7744
        .extern func_ov004_021e925c
        .extern func_ov004_021fe9e4
        .extern func_ov004_021feac4
        .global func_ov004_021e92a0
        .arm
func_ov004_021e92a0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x3
    mov r1, #0x1
    mov r2, #0x3f
    mov r3, #0x40
    bl func_ov004_021fe9e4
    mov r0, #0x3
    mov r1, #0x0
    mov r2, #0x3f
    mov r3, #0x40
    bl func_ov004_021fe9e4
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021e925c
