; func_ov004_021fdbd8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c6c
        .extern func_020444b0
        .extern func_020930b0
        .extern func_ov004_021f8298
        .extern func_ov004_021fb8ac
        .extern func_ov004_021fcf58
        .global func_ov004_021fdbd8
        .arm
func_ov004_021fdbd8:
    stmdb sp!, {r4, lr}
    ldr r2, _LIT0
    mov r4, r1
    str r0, [r2]
    add r0, r0, #0xb00
    bl func_ov004_021fb8ac
    ldr r1, _LIT0
    mov r3, #0x0
    ldr r0, [r1]
    mov r2, #0x1
    add r0, r0, #0x600
    strh r3, [r0, #0x48]
    ldr r0, [r1]
    add r0, r0, #0x600
    strh r3, [r0, #0x4a]
    ldr r0, [r1]
    strb r2, [r0, #0xa90]
    ldr r0, [r1]
    strb r2, [r0, #0xa91]
    ldr r0, [r1]
    str r3, [r0, #0xa9c]
    bl func_ov004_021fcf58
    ldr r0, _LIT0
    ldr r3, [r4]
    ldr r2, [r0]
    mov r1, #0x2
    str r3, [r2, #0xab4]
    ldr r3, [r4, #0x4]
    ldr r2, [r0]
    str r3, [r2, #0xab8]
    ldr r3, [r4, #0x8]
    ldr r2, [r0]
    str r3, [r2, #0xabc]
    ldr r3, [r4, #0xc]
    ldr r2, [r0]
    str r3, [r2, #0xac0]
    ldr r3, [r4, #0x10]
    ldr r2, [r0]
    str r3, [r2, #0xac4]
    ldr r3, [r4, #0x14]
    ldr r2, [r0]
    str r3, [r2, #0xac8]
    ldrb r3, [r4, #0x18]
    ldr r2, [r0]
    strb r3, [r2, #0xa92]
    ldr r0, [r0]
    strb r1, [r0, #0xacc]
    bl func_020930b0
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldr r1, [r1]
    add r0, r1, r0
    bl func_020444b0
    bl func_020930b0
    bl func_ov004_021f8298
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0xaa4]
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293c6c
_LIT1: .word 0x0000064c
