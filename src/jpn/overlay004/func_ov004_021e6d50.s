; func_ov004_021e6d50 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022090c0
        .extern data_ov004_022938c0
        .extern func_ov004_021e618c
        .extern func_ov004_021e62f4
        .extern func_ov004_021e6d30
        .extern func_ov004_021fdf18
        .extern func_ov004_0220086c
        .global func_ov004_021e6d50
        .arm
func_ov004_021e6d50:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    add r2, sp, #0x0
    ldr r0, [r0, #0x40]
    add r3, sp, #0x4
    mov r1, #0x0
    bl func_ov004_021fdf18
    ldr r0, _LIT1
    ldr r1, [sp, #0x4]
    ldrh r0, [r0, #0x2]
    sub r1, r1, #0xc
    str r1, [sp, #0x4]
    cmp r1, r0
    ble .L_54
    mov r0, #0x4
    bl func_ov004_021e62f4
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_54:
    mov r1, r0
    mov r0, #0x4
    bl func_ov004_021e62f4
    bl func_ov004_021e618c
    ldr r1, _LIT2
    mov r0, r4
    bl func_ov004_0220086c
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022938c0
_LIT1: .word data_ov004_022090c0
_LIT2: .word func_ov004_021e6d30
