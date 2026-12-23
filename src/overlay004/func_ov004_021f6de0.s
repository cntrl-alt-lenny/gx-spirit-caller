; func_ov004_021f6de0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e3620
        .extern func_ov004_021e7958
        .extern func_ov004_021f6d68
        .extern func_ov004_021feaa8
        .global func_ov004_021f6de0
        .arm
func_ov004_021f6de0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e3620
    mov r0, #0x8
    bl func_ov004_021feaa8
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f6d68
