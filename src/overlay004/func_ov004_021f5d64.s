; func_ov004_021f5d64 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c08
        .extern func_ov004_021e3030
        .extern func_ov004_021e3834
        .extern func_ov004_021e3a0c
        .extern func_ov004_021e3ac0
        .extern func_ov004_021e3e48
        .extern func_ov004_021e407c
        .extern func_ov004_021e78e0
        .extern func_ov004_021e7958
        .extern func_ov004_021f5b94
        .extern func_ov004_021f5c08
        .extern func_ov004_021f5ca0
        .extern func_ov004_021f8be8
        .global func_ov004_021f5d64
        .arm
func_ov004_021f5d64:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f5ca0
    add r1, sp, #0x0
    mov r0, #0x0
    bl func_ov004_021e78e0
    ldr r0, [sp]
    cmp r0, #0x0
    bne .L_40
    mov r0, #0x31
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3834
.L_40:
    mov r0, #0x2
    bl func_ov004_021e3ac0
    ldr r0, [sp]
    cmp r0, #0x0
    bne .L_58
    bl func_ov004_021e3e48
.L_58:
    mov r0, #0x2c
    bl func_ov004_021e3a0c
    mov r0, #0x0
    bl func_ov004_021e3030
    bl func_ov004_021f5c08
    mov r0, #0x0
    bl func_ov004_021e407c
    mov r0, #0xc
    bl func_ov004_021f8be8
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c08
_LIT1: .word func_ov004_021f5b94
