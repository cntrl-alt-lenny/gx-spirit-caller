; func_ov004_021eb64c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b88
        .extern func_ov004_021e3834
        .extern func_ov004_021e3a0c
        .extern func_ov004_021e7958
        .extern func_ov004_021eb540
        .extern func_ov004_021eb5b0
        .global func_ov004_021eb64c
        .arm
func_ov004_021eb64c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021eb5b0
    mov r0, #0x20
    bl func_ov004_021e3a0c
    mov r0, #0x3c
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3834
    ldr r1, _LIT0
    strb r0, [r1]
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b88
_LIT1: .word func_ov004_021eb540
