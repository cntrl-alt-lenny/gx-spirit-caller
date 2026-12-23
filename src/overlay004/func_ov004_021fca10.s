; func_ov004_021fca10 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c68
        .extern func_0209ee10
        .extern func_ov004_021fc864
        .extern func_ov004_021fcc10
        .global func_ov004_021fca10
        .arm
func_ov004_021fca10:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x40]
    sub r0, r0, #0x4
    cmp r0, #0x2
    addls sp, sp, #0x4
    movls r0, #0x1
    ldmlsia sp!, {pc}
    ldr r0, _LIT1
    bl func_0209ee10
    cmp r0, #0x2
    beq .L_48
    bl func_ov004_021fcc10
    add sp, sp, #0x4
    mov r0, #0x0
    ldmia sp!, {pc}
.L_48:
    ldr r1, _LIT0
    mov r3, #0x0
    ldr r2, [r1]
    mov r0, #0x1
    strh r3, [r2, #0x50]
    ldr r1, [r1]
    strh r0, [r1, #0x52]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c68
_LIT1: .word func_ov004_021fc864
