; func_ov004_021eac30 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e3a0c
        .extern func_ov004_021e7958
        .extern func_ov004_021eab78
        .extern func_ov004_021eabb4
        .global func_ov004_021eac30
        .arm
func_ov004_021eac30:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021eabb4
    mov r0, #0x1a
    bl func_ov004_021e3a0c
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021eab78
