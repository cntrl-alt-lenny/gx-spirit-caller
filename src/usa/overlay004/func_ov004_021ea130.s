; func_ov004_021ea130 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022091e4
        .extern data_ov004_02209230
        .extern data_ov004_02209232
        .extern data_ov004_02209234
        .extern data_ov004_02209236
        .extern data_ov004_0229390c
        .extern data_ov004_02293910
        .extern data_ov004_02293918
        .extern func_ov004_021e3620
        .extern func_ov004_021e39e4
        .extern func_ov004_021e3c54
        .extern func_ov004_021e7744
        .extern func_ov004_021e9f38
        .extern func_ov004_021e9f94
        .extern func_ov004_021f8ac0
        .extern func_ov004_021fe590
        .global func_ov004_021ea130
        .arm
func_ov004_021ea130:
    stmdb sp!, {r4, lr}
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021e9f94
    mov r0, #0x10
    bl func_ov004_021e3c54
    mov r0, #0x3
    bl func_ov004_021f8ac0
    mov r0, #0x39
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3620
    mov r0, #0x0
    mov r1, #0x5b
    bl func_ov004_021fe590
    ldr r3, _LIT1
    ldr r1, _LIT2
    str r0, [r3]
    ldrh ip, [r1]
    ldrh r2, [r1, #0x2]
    ldr r1, _LIT3
    ldr lr, [r0]
    and r4, ip, r1
    and ip, r2, #0xff
    ldr r1, _LIT4
    ldr r2, _LIT5
    and r1, lr, r1
    orr r1, r1, ip
    orr r1, r1, r4, lsl #0x10
    str r1, [r0]
    ldr lr, [r3]
    ldr r0, _LIT6
    ldrh r3, [lr, #0x4]
    ldr r1, _LIT7
    ldr ip, _LIT8
    bic r3, r3, #0xc00
    orr r3, r3, #0xc00
    strh r3, [lr, #0x4]
    ldrb r2, [r2]
    ldr r3, _LIT9
    mov lr, r2, lsl #0x3
    ldrh r0, [r0, lr]
    ldrh r1, [r1, lr]
    ldrh r2, [ip, lr]
    ldrh r3, [r3, lr]
    bl func_ov004_021e39e4
    ldr r0, _LIT10
    bl func_ov004_021e7744
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293910
_LIT1: .word data_ov004_02293918
_LIT2: .word data_ov004_022091e4
_LIT3: .word 0x000001ff
_LIT4: .word 0xfe00ff00
_LIT5: .word data_ov004_0229390c
_LIT6: .word data_ov004_02209230
_LIT7: .word data_ov004_02209234
_LIT8: .word data_ov004_02209232
_LIT9: .word data_ov004_02209236
_LIT10: .word func_ov004_021e9f38
