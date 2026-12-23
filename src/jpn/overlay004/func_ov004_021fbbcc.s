; func_ov004_021fbbcc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a08
        .extern func_ov004_021fbb48
        .global func_ov004_021fbbcc
        .arm
func_ov004_021fbbcc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r2, _LIT0
    mov r0, #0x0
    ldr r1, [r2]
    mov r3, #0x1
    add r1, r1, #0x1000
    str r0, [r1, #0x2a4]
    ldr r1, [r2]
    add r1, r1, #0x1000
    str r0, [r1, #0x2a0]
    ldr r1, [r2]
    str r0, [r1, #0x48]
    ldr r1, [r2]
    strh r0, [r1, #0x50]
    ldr r1, [r2]
    strh r3, [r1, #0x52]
    ldr r1, [r2]
    str r0, [r1, #0x54]
    ldr r1, [r2]
    str r0, [r1]
    ldr r1, [r2]
    strh r0, [r1, #0x4]
    ldr r1, [r2]
    str r0, [r1, #0x4c]
    bl func_ov004_021fbb48
    cmp r0, #0x0
    movne r0, #0x1
    moveq r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a08
