; func_ov004_021f4540 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220971c
        .extern data_ov004_0220971e
        .extern data_ov004_02293bf0
        .extern data_ov004_02293bf4
        .extern func_ov004_021fe1b0
        .extern func_ov004_021fe224
        .extern func_ov004_021fe478
        .extern func_ov004_021fe828
        .global func_ov004_021f4540
        .arm
func_ov004_021f4540:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldrb r2, [r1]
    ldr r0, [r0]
    mov r1, #0x0
    sub r4, r2, #0x4
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x10]
    bl func_ov004_021fe478
    mov r2, r0
    mov r0, #0x0
    mov r1, #0x32
    bl func_ov004_021fe828
    ldr r0, _LIT1
    add r3, r4, #0x3
    ldr r2, [r0]
    ldr r1, _LIT2
    mov r3, r3, lsl #0x2
    ldr r0, _LIT3
    add ip, r2, r4, lsl #0x2
    ldrh r2, [r1, r3]
    ldrh r3, [r0, r3]
    ldr r0, [ip, #0x10]
    mvn r1, #0x0
    bl func_ov004_021fe224
    ldr r0, _LIT1
    mvn r1, #0x0
    ldr r0, [r0]
    mov r2, #0x3
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x10]
    bl func_ov004_021fe1b0
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293bf0
_LIT1: .word data_ov004_02293bf4
_LIT2: .word data_ov004_0220971c
_LIT3: .word data_ov004_0220971e
