; func_ov004_021f4eb8 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02209544
        .extern data_ov004_0229399c
        .extern data_ov004_022939a4
        .extern func_ov004_021f6f18
        .global func_ov004_021f4eb8
        .arm
func_ov004_021f4eb8:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldr r0, _LIT0
    ldr r1, _LIT1
    ldrb lr, [r0]
    ldrb ip, [r0, #0x1]
    ldrb r3, [r0, #0x2]
    ldrb r2, [r0, #0x3]
    ldr r0, _LIT2
    ldrsb r1, [r1]
    add r4, sp, #0x0
    strb lr, [sp]
    strb ip, [sp, #0x1]
    strb r3, [sp, #0x2]
    strb r2, [sp, #0x3]
    ldrb r1, [r4, r1]
    ldr r0, [r0]
    mov r2, r1
    bl func_ov004_021f6f18
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02209544
_LIT1: .word data_ov004_0229399c
_LIT2: .word data_ov004_022939a4
