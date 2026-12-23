; func_ov004_021ec9d8 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293950
        .extern data_ov004_02293954
        .extern func_0208bca0
        .global func_ov004_021ec9d8
        .arm
func_ov004_021ec9d8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x56]
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    ldr r0, _LIT1
    mov r1, #0x1c
    ldrh r0, [r0]
    bl func_0208bca0
    ldr r1, _LIT2
    sub r2, r0, #0x32
    ldr r0, _LIT3
    and r2, r1, r2, lsl #0x10
    ldr r1, _LIT4
    str r2, [r0]
    ldr r0, _LIT0
    str r2, [r1]
    ldr r0, [r0]
    mov r1, #0x0
    strb r1, [r0, #0x56]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293954
_LIT1: .word data_ov004_02293950
_LIT2: .word 0x01ff0000
_LIT3: .word 0x04000010
_LIT4: .word 0x04000018
