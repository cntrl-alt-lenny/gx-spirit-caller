; func_ov004_021f69b8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c14
        .extern func_ov004_021e3834
        .extern func_ov004_021e3a0c
        .extern func_ov004_021e3ac0
        .extern func_ov004_021e3e68
        .extern func_ov004_021e7958
        .extern func_ov004_021f6898
        .extern func_ov004_021f68f4
        .global func_ov004_021f69b8
        .arm
func_ov004_021f69b8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f68f4
    mov r0, #0x8
    bl func_ov004_021e3e68
    mov r0, #0x38
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3834
    mov r0, #0x1
    bl func_ov004_021e3ac0
    mov r0, #0x27
    bl func_ov004_021e3a0c
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c14
_LIT1: .word func_ov004_021f6898
