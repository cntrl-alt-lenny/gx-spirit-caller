; func_ov004_021f6318 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e3834
        .extern func_ov004_021e3e48
        .extern func_ov004_021e78e0
        .extern func_ov004_021e7958
        .extern func_ov004_021f6238
        .extern func_ov004_021f6294
        .extern func_ov004_021f7f0c
        .extern func_ov004_021f84d8
        .global func_ov004_021f6318
        .arm
func_ov004_021f6318:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f7f0c
    add r1, sp, #0x0
    mov r0, #0x0
    bl func_ov004_021e78e0
    bl func_ov004_021f6294
    mov r0, #0x31
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3834
    ldr r0, [sp]
    cmp r0, #0x2
    beq .L_3c
    bl func_ov004_021e3e48
.L_3c:
    ldr r0, [sp]
    cmp r0, #0x1
    bne .L_4c
    bl func_ov004_021f84d8
.L_4c:
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f6238
