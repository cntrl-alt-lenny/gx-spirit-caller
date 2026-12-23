; func_ov004_021e8f50 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209408
        .extern data_ov004_0220940a
        .extern data_ov004_0220940c
        .extern data_ov004_0220940e
        .extern data_ov004_02293b60
        .extern func_ov004_021e3834
        .extern func_ov004_021e3bf8
        .extern func_ov004_021e3e68
        .extern func_ov004_021e7958
        .extern func_ov004_021e8e00
        .extern func_ov004_021e8e5c
        .extern func_ov004_021f8d20
        .global func_ov004_021e8f50
        .arm
func_ov004_021e8f50:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e8e5c
    mov r0, #0x0
    bl func_ov004_021e3e68
    mov r0, #0x2e
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3834
    mov r0, #0x4
    bl func_ov004_021f8d20
    ldr r0, _LIT0
    ldr r3, _LIT1
    ldrb r0, [r0]
    ldr r1, _LIT2
    ldr r2, _LIT3
    mov ip, r0, lsl #0x3
    ldrh r0, [r3, ip]
    ldrh r1, [r1, ip]
    ldrh r2, [r2, ip]
    ldr r3, _LIT4
    ldrh r3, [r3, ip]
    bl func_ov004_021e3bf8
    ldr r0, _LIT5
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b60
_LIT1: .word data_ov004_02209408
_LIT2: .word data_ov004_0220940c
_LIT3: .word data_ov004_0220940a
_LIT4: .word data_ov004_0220940e
_LIT5: .word func_ov004_021e8e00
