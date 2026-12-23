; func_ov004_021fa208 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220998c
        .extern data_ov004_022099a4
        .extern data_ov004_02209a0c
        .extern data_ov004_02209a0e
        .extern data_ov004_02293c44
        .extern func_ov004_021fe1b0
        .extern func_ov004_021fe224
        .extern func_ov004_021fe478
        .extern func_ov004_021fe828
        .global func_ov004_021fa208
        .arm
func_ov004_021fa208:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    mov r1, #0x0
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x8]
    bl func_ov004_021fe478
    ldr r1, _LIT0
    mov r2, r0
    ldr r0, [r1]
    ldr r1, _LIT1
    ldrb r3, [r0, #0x1c]
    mov r0, #0x0
    add r1, r1, r3, lsl #0x1
    ldrb r1, [r4, r1]
    add r1, r1, #0x1
    bl func_ov004_021fe828
    ldr r0, _LIT0
    ldr r2, _LIT2
    ldr r0, [r0]
    ldr r1, _LIT3
    ldrb lr, [r0, #0x1c]
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x8]
    add r2, r2, lr, lsl #0x1
    ldrb r3, [r4, r2]
    add r2, r1, lr, lsl #0x3
    mvn r1, #0x0
    mov ip, r3, lsl #0x2
    ldrh r2, [ip, r2]
    ldr r3, _LIT4
    add r3, r3, lr, lsl #0x3
    ldrh r3, [ip, r3]
    bl func_ov004_021fe224
    ldr r0, _LIT0
    mvn r1, #0x0
    ldr r0, [r0]
    mov r2, #0x0
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x8]
    bl func_ov004_021fe1b0
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293c44
_LIT1: .word data_ov004_022099a4
_LIT2: .word data_ov004_0220998c
_LIT3: .word data_ov004_02209a0c
_LIT4: .word data_ov004_02209a0e
