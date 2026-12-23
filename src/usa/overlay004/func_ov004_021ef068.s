; func_ov004_021ef068 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e7744
        .extern func_ov004_021ef02c
        .extern func_ov004_021fe848
        .global func_ov004_021ef068
        .arm
func_ov004_021ef068:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x8
    bl func_ov004_021fe848
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021ef02c
