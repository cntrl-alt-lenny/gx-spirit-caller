; func_ov004_021eaf3c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021e7744
        .extern func_ov004_021e80e4
        .extern func_ov004_021eaf24
        .extern func_ov004_021feac4
        .global func_ov004_021eaf3c
        .arm
func_ov004_021eaf3c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x0
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e80e4
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021eaf24
