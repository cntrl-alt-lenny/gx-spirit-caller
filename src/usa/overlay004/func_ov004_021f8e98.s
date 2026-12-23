; func_ov004_021f8e98 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0220969c
        .extern data_ov004_022939dc
        .extern func_ov004_021f8dc0
        .extern func_ov004_021fdf18
        .extern func_ov004_021fdfc4
        .extern func_ov004_0220086c
        .global func_ov004_021f8e98
        .arm
func_ov004_021f8e98:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    add r2, sp, #0x0
    ldr r0, [r0, #0x10]
    add r3, sp, #0x4
    mov r1, #0x0
    bl func_ov004_021fdf18
    ldr r1, _LIT1
    ldr r0, [sp]
    ldrh ip, [r1, #0xc]
    sub r2, r0, #0x8
    str r2, [sp]
    cmp r2, ip
    ble .L_64
    ldr r0, _LIT0
    ldrh r3, [r1, #0x12]
    ldr r0, [r0]
    mvn r1, #0x0
    ldr r0, [r0, #0x10]
    bl func_ov004_021fdfc4
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_64:
    ldr r0, _LIT0
    str ip, [sp]
    ldr r0, [r0]
    ldrh r3, [r1, #0x12]
    ldr r0, [r0, #0x10]
    mov r2, ip
    mvn r1, #0x0
    bl func_ov004_021fdfc4
    ldr r1, _LIT2
    mov r0, r4
    bl func_ov004_0220086c
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022939dc
_LIT1: .word data_ov004_0220969c
_LIT2: .word func_ov004_021f8dc0
