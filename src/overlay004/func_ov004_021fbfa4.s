; func_ov004_021fbfa4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220b3a0
        .extern data_ov004_02293c64
        .extern data_ov004_02293c68
        .extern func_02093bfc
        .extern func_ov004_021fbeac
        .extern func_ov004_021fcc30
        .global func_ov004_021fbfa4
        .arm
func_ov004_021fbfa4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x40]
    cmp r0, #0x7
    beq .L_20
    bl func_02093bfc
.L_20:
    mov r0, #0x1
    bl func_ov004_021fcc30
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrh r0, [r0, #0x60]
    bl func_ov004_021fbeac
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
_LIT0: .word data_ov004_02293c68
_LIT1: .word data_ov004_02293c64
_LIT2: .word data_ov004_0220b3a0
