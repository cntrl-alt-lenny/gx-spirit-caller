; func_ov004_021e96f8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e3a0c
        .extern func_ov004_021e7958
        .extern func_ov004_021e9620
        .extern func_ov004_021e965c
        .extern func_ov004_021f81a4
        .global func_ov004_021e96f8
        .arm
func_ov004_021e96f8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e965c
    mov r0, #0x19
    bl func_ov004_021e3a0c
    bl func_ov004_021f81a4
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021e9620
