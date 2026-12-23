; func_ov004_021f5b04 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939a8
        .extern func_ov004_021e2e1c
        .extern func_ov004_021e3620
        .extern func_ov004_021e37f8
        .extern func_ov004_021e38ac
        .extern func_ov004_021e3c34
        .extern func_ov004_021e3e68
        .extern func_ov004_021e76cc
        .extern func_ov004_021e7744
        .extern func_ov004_021f5934
        .extern func_ov004_021f59a8
        .extern func_ov004_021f5a40
        .extern func_ov004_021f8988
        .global func_ov004_021f5b04
        .arm
func_ov004_021f5b04:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f5a40
    add r1, sp, #0x0
    mov r0, #0x0
    bl func_ov004_021e76cc
    ldr r0, [sp]
    cmp r0, #0x0
    bne .L_40
    mov r0, #0x31
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3620
.L_40:
    mov r0, #0x2
    bl func_ov004_021e38ac
    ldr r0, [sp]
    cmp r0, #0x0
    bne .L_58
    bl func_ov004_021e3c34
.L_58:
    mov r0, #0x2c
    bl func_ov004_021e37f8
    mov r0, #0x0
    bl func_ov004_021e2e1c
    bl func_ov004_021f59a8
    mov r0, #0x0
    bl func_ov004_021e3e68
    mov r0, #0xc
    bl func_ov004_021f8988
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939a8
_LIT1: .word func_ov004_021f5934
