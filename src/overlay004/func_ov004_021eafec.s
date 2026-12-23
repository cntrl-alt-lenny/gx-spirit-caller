; func_ov004_021eafec - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b80
        .extern func_ov004_021e3834
        .extern func_ov004_021e3a0c
        .extern func_ov004_021e3e68
        .extern func_ov004_021e7958
        .extern func_ov004_021eaef4
        .extern func_ov004_021eaf50
        .global func_ov004_021eafec
        .arm
func_ov004_021eafec:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021eaf50
    mov r0, #0x13
    bl func_ov004_021e3e68
    mov r0, #0x3c
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3834
    mov r0, #0x1b
    bl func_ov004_021e3a0c
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b80
_LIT1: .word func_ov004_021eaef4
