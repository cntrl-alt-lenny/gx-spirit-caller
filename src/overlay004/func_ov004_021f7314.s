; func_ov004_021f7314 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c28
        .extern func_ov004_021fe224
        .global func_ov004_021f7314
        .arm
func_ov004_021f7314:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    mvn r1, #0x0
    ldrh r3, [r0, #0x12]
    ldrh r2, [r0, #0x10]
    ldr r0, [r0]
    add r3, r4, r3
    bl func_ov004_021fe224
    ldr r0, _LIT0
    ldr r0, [r0]
    strb r4, [r0, #0x1a]
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293c28
