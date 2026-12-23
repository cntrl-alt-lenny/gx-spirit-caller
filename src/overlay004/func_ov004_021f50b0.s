; func_ov004_021f50b0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bf4
        .extern func_ov004_021e3834
        .extern func_ov004_021e3ac0
        .extern func_ov004_021e3e68
        .extern func_ov004_021e7958
        .extern func_ov004_021f47f8
        .extern func_ov004_021f4e20
        .extern func_ov004_021f4e7c
        .extern func_ov004_021f4f98
        .extern func_ov004_021ff97c
        .global func_ov004_021f50b0
        .arm
func_ov004_021f50b0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x20
    mov r1, #0x4
    bl func_ov004_021ff97c
    ldr r1, _LIT0
    mov r2, #0x0
    str r0, [r1]
    strb r2, [r0, #0x1d]
    bl func_ov004_021f4f98
    mov r0, #0x1
    bl func_ov004_021e3e68
    mov r0, #0x2f
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3834
    mov r0, #0x0
    bl func_ov004_021e3ac0
    bl func_ov004_021f4e7c
    bl func_ov004_021f47f8
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bf4
_LIT1: .word func_ov004_021f4e20
