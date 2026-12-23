; func_ov004_021ea344 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209444
        .extern data_ov004_02209490
        .extern data_ov004_02209492
        .extern data_ov004_02209494
        .extern data_ov004_02209496
        .extern data_ov004_02293b6c
        .extern data_ov004_02293b70
        .extern data_ov004_02293b78
        .extern func_ov004_021e3834
        .extern func_ov004_021e3bf8
        .extern func_ov004_021e3e68
        .extern func_ov004_021e7958
        .extern func_ov004_021ea14c
        .extern func_ov004_021ea1a8
        .extern func_ov004_021f8d20
        .extern func_ov004_021fe7f0
        .global func_ov004_021ea344
        .arm
func_ov004_021ea344:
    stmdb sp!, {r4, lr}
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021ea1a8
    mov r0, #0x10
    bl func_ov004_021e3e68
    mov r0, #0x3
    bl func_ov004_021f8d20
    mov r0, #0x39
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3834
    mov r0, #0x0
    mov r1, #0x5b
    bl func_ov004_021fe7f0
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
    bl func_ov004_021e3bf8
    ldr r0, _LIT10
    bl func_ov004_021e7958
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293b70
_LIT1: .word data_ov004_02293b78
_LIT2: .word data_ov004_02209444
_LIT3: .word 0x000001ff
_LIT4: .word 0xfe00ff00
_LIT5: .word data_ov004_02293b6c
_LIT6: .word data_ov004_02209490
_LIT7: .word data_ov004_02209494
_LIT8: .word data_ov004_02209492
_LIT9: .word data_ov004_02209496
_LIT10: .word func_ov004_021ea14c
