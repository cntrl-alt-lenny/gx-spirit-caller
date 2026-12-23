; func_ov004_021e32b0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293ac8
        .extern func_ov004_021e3234
        .extern func_ov004_021e3574
        .extern func_ov004_021fe178
        .extern func_ov004_02200acc
        .global func_ov004_021e32b0
        .arm
func_ov004_021e32b0:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    add r2, sp, #0x0
    ldr r0, [r0, #0x8]
    add r3, sp, #0x4
    mov r1, #0x0
    bl func_ov004_021fe178
    ldr r0, [sp, #0x4]
    add r0, r0, #0x4
    str r0, [sp, #0x4]
    bl func_ov004_021e3574
    ldr r0, [sp, #0x4]
    cmp r0, #0xc0
    addlt sp, sp, #0x8
    ldmltia sp!, {r4, pc}
    ldr r1, _LIT1
    mov r0, r4
    bl func_ov004_02200acc
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293ac8
_LIT1: .word func_ov004_021e3234
