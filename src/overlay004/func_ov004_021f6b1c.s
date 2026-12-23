; func_ov004_021f6b1c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e7958
        .extern func_ov004_021f6af0
        .extern func_ov004_021f8be8
        .extern func_ov004_021fa838
        .extern func_ov004_021fa84c
        .global func_ov004_021f6b1c
        .arm
func_ov004_021f6b1c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fa838
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x6
    bl func_ov004_021f8be8
    bl func_ov004_021fa84c
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f6af0
