; func_ov004_021ec684 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e7744
        .extern func_ov004_021ec650
        .extern func_ov004_021f8988
        .extern func_ov004_021fa5d8
        .extern func_ov004_021fa5ec
        .global func_ov004_021ec684
        .arm
func_ov004_021ec684:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fa5d8
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x6
    bl func_ov004_021f8988
    bl func_ov004_021fa5ec
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021ec650
