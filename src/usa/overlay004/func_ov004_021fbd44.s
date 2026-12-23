; func_ov004_021fbd44 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0220b140
        .extern data_ov004_02293a04
        .extern data_ov004_02293a08
        .extern func_02093b08
        .extern func_ov004_021fbc4c
        .extern func_ov004_021fc9d0
        .global func_ov004_021fbd44
        .arm
func_ov004_021fbd44:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x40]
    cmp r0, #0x7
    beq .L_20
    bl func_02093b08
.L_20:
    mov r0, #0x1
    bl func_ov004_021fc9d0
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrh r0, [r0, #0x60]
    bl func_ov004_021fbc4c
    ldr r2, _LIT0
    ldr r1, _LIT1
    ldr r3, [r2]
    strh r0, [r3, #0x5c]
    ldr r3, [r1]
    cmp r3, #0x0
    beq .L_68
    ldr r0, [r2]
    ldr r1, _LIT2
    ldrh r2, [r0, #0x5c]
    mov r0, #0x8000000
    blx r3
.L_68:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrh r0, [r0, #0x5c]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a08
_LIT1: .word data_ov004_02293a04
_LIT2: .word data_ov004_0220b140
