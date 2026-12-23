; func_ov004_021f42e0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022094bc
        .extern data_ov004_022094be
        .extern data_ov004_02293990
        .extern data_ov004_02293994
        .extern func_ov004_021fdf50
        .extern func_ov004_021fdfc4
        .extern func_ov004_021fe218
        .extern func_ov004_021fe5c8
        .global func_ov004_021f42e0
        .arm
func_ov004_021f42e0:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldrb r2, [r1]
    ldr r0, [r0]
    mov r1, #0x0
    sub r4, r2, #0x4
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x10]
    bl func_ov004_021fe218
    mov r2, r0
    mov r0, #0x0
    mov r1, #0x32
    bl func_ov004_021fe5c8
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
    bl func_ov004_021fdfc4
    ldr r0, _LIT1
    mvn r1, #0x0
    ldr r0, [r0]
    mov r2, #0x3
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x10]
    bl func_ov004_021fdf50
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293990
_LIT1: .word data_ov004_02293994
_LIT2: .word data_ov004_022094bc
_LIT3: .word data_ov004_022094be
