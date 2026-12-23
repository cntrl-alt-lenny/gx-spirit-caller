; func_ov004_021fa7bc - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c44
        .extern func_0208e254
        .extern func_ov004_021fa6d8
        .extern func_ov004_02200acc
        .global func_ov004_021fa7bc
        .arm
func_ov004_021fa7bc:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, r0
    ldr r3, [r1]
    ldr r0, _LIT1
    ldrsb r2, [r3, #0x1a]
    sub r2, r2, #0x1
    strb r2, [r3, #0x1a]
    ldr r1, [r1]
    ldrsb r1, [r1, #0x1a]
    bl func_0208e254
    ldr r1, _LIT0
    mvn r0, #0xb
    ldr r1, [r1]
    ldrsb r1, [r1, #0x1a]
    cmp r1, r0
    ldmgtia sp!, {r4, pc}
    ldr r1, _LIT2
    mov r0, r4
    bl func_ov004_02200acc
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293c44
_LIT1: .word 0x04000050
_LIT2: .word func_ov004_021fa6d8
