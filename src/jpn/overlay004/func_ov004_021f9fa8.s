; func_ov004_021f9fa8 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220972c
        .extern data_ov004_02209744
        .extern data_ov004_022097ac
        .extern data_ov004_022097ae
        .extern data_ov004_022939e4
        .extern func_ov004_021fdf50
        .extern func_ov004_021fdfc4
        .extern func_ov004_021fe218
        .extern func_ov004_021fe5c8
        .global func_ov004_021f9fa8
        .arm
func_ov004_021f9fa8:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    mov r1, #0x0
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x8]
    bl func_ov004_021fe218
    ldr r1, _LIT0
    mov r2, r0
    ldr r0, [r1]
    ldr r1, _LIT1
    ldrb r3, [r0, #0x1c]
    mov r0, #0x0
    add r1, r1, r3, lsl #0x1
    ldrb r1, [r4, r1]
    add r1, r1, #0x1
    bl func_ov004_021fe5c8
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
    bl func_ov004_021fdfc4
    ldr r0, _LIT0
    mvn r1, #0x0
    ldr r0, [r0]
    mov r2, #0x0
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x8]
    bl func_ov004_021fdf50
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022939e4
_LIT1: .word data_ov004_02209744
_LIT2: .word data_ov004_0220972c
_LIT3: .word data_ov004_022097ac
_LIT4: .word data_ov004_022097ae
