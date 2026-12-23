; func_ov004_021f60b8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e3620
        .extern func_ov004_021e3c34
        .extern func_ov004_021e76cc
        .extern func_ov004_021e7744
        .extern func_ov004_021f5fd8
        .extern func_ov004_021f6034
        .extern func_ov004_021f7cac
        .extern func_ov004_021f8278
        .global func_ov004_021f60b8
        .arm
func_ov004_021f60b8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f7cac
    add r1, sp, #0x0
    mov r0, #0x0
    bl func_ov004_021e76cc
    bl func_ov004_021f6034
    mov r0, #0x31
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3620
    ldr r0, [sp]
    cmp r0, #0x2
    beq .L_3c
    bl func_ov004_021e3c34
.L_3c:
    ldr r0, [sp]
    cmp r0, #0x1
    bne .L_4c
    bl func_ov004_021f8278
.L_4c:
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f5fd8
