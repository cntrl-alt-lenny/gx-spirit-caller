; func_ov004_021f3678 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e7958
        .extern func_ov004_021f3660
        .extern func_ov004_021fed24
        .global func_ov004_021f3678
        .arm
func_ov004_021f3678:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x0
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f3660
