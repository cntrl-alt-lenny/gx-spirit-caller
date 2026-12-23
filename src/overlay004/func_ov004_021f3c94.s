; func_ov004_021f3c94 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293be4
        .extern func_ov004_021e3030
        .extern func_ov004_021e3834
        .extern func_ov004_021e3a0c
        .extern func_ov004_021e3ac0
        .extern func_ov004_021e3e48
        .extern func_ov004_021e7958
        .extern func_ov004_021f3b74
        .extern func_ov004_021f3bd0
        .extern func_ov004_021f8be8
        .global func_ov004_021f3c94
        .arm
func_ov004_021f3c94:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f3bd0
    bl func_ov004_021e3e48
    mov r0, #0x37
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3834
    mov r0, #0x2
    bl func_ov004_021e3ac0
    mov r0, #0x24
    bl func_ov004_021e3a0c
    mov r0, #0x0
    bl func_ov004_021e3030
    mov r0, #0xb
    bl func_ov004_021f8be8
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293be4
_LIT1: .word func_ov004_021f3b74
