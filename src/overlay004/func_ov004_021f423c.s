; func_ov004_021f423c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293be8
        .extern data_ov004_02293bec
        .extern func_ov004_021e3030
        .extern func_ov004_021e3834
        .extern func_ov004_021e3a0c
        .extern func_ov004_021e3ac0
        .extern func_ov004_021e3e48
        .extern func_ov004_021e7958
        .extern func_ov004_021f411c
        .extern func_ov004_021f4178
        .extern func_ov004_021f7e28
        .extern func_ov004_021f7f48
        .extern func_ov004_021f8be8
        .global func_ov004_021f423c
        .arm
func_ov004_021f423c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r2, #0x0
    ldr r0, _LIT1
    strh r2, [r1]
    strb r2, [r0]
    bl func_ov004_021f4178
    mov r0, #0x33
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3834
    bl func_ov004_021e3e48
    mov r0, #0x2
    bl func_ov004_021e3ac0
    mov r0, #0x33
    bl func_ov004_021e3a0c
    mov r0, #0x0
    bl func_ov004_021e3030
    bl func_ov004_021f7f48
    bl func_ov004_021f7e28
    mov r0, #0xa
    bl func_ov004_021f8be8
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bec
_LIT1: .word data_ov004_02293be8
_LIT2: .word func_ov004_021f411c
