; func_ov004_021f4168 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02209490
        .extern data_ov004_022094bc
        .extern data_ov004_022094be
        .extern data_ov004_02293990
        .extern data_ov004_02293994
        .extern func_ov004_021e7744
        .extern func_ov004_021f4138
        .extern func_ov004_021f7ff4
        .extern func_ov004_021f8988
        .extern func_ov004_021fa5d8
        .extern func_ov004_021fa5ec
        .extern func_ov004_021fdf50
        .extern func_ov004_021fdfc4
        .extern func_ov004_021fe218
        .extern func_ov004_021fe224
        .extern func_ov004_021fe5c8
        .global func_ov004_021f4168
        .arm
func_ov004_021f4168:
    stmdb sp!, {r4, lr}
    ldr r0, _LIT0
    ldrb r0, [r0]
    sub r4, r0, #0x4
    bl func_ov004_021fa5d8
    cmp r0, #0x0
    beq .L_d4
    cmp r0, #0x1
    ldmneia sp!, {r4, pc}
    mov r0, #0xe
    bl func_ov004_021f8988
    mov r0, r4
    bl func_ov004_021f7ff4
    ldr r0, _LIT1
    mov r1, #0x0
    ldr r0, [r0]
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x4]
    bl func_ov004_021fe218
    ldr r1, _LIT2
    mov r2, r0
    ldrb r1, [r1, #0x3]
    mov r0, #0x0
    bl func_ov004_021fe5c8
    ldr r0, _LIT1
    mov ip, r4, lsl #0x2
    ldr r0, [r0]
    mvn r1, #0x0
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x4]
    ldr r2, _LIT3
    ldr r3, _LIT4
    ldrh r2, [r2, ip]
    ldrh r3, [r3, ip]
    bl func_ov004_021fdfc4
    ldr r0, _LIT1
    mvn r1, #0x0
    ldr r0, [r0]
    mov r2, #0x3
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x4]
    bl func_ov004_021fdf50
    ldr r0, _LIT1
    ldr r0, [r0]
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x10]
    bl func_ov004_021fe224
    mov r1, #0x0
    ldr r0, _LIT1
    ldr r0, [r0]
    add r0, r0, r4, lsl #0x2
    str r1, [r0, #0x10]
    b .L_150
.L_d4:
    mov r0, #0x7
    bl func_ov004_021f8988
    ldr r0, _LIT1
    mov r1, #0x0
    ldr r0, [r0]
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x10]
    bl func_ov004_021fe218
    mov r2, r0
    mov r0, #0x0
    mov r1, #0x11
    bl func_ov004_021fe5c8
    ldr r0, _LIT1
    add r1, r4, #0x3
    ldr r0, [r0]
    mov ip, r1, lsl #0x2
    ldr r2, _LIT3
    ldr r3, _LIT4
    add r0, r0, r4, lsl #0x2
    ldrh r2, [r2, ip]
    ldrh r3, [r3, ip]
    ldr r0, [r0, #0x10]
    mvn r1, #0x0
    bl func_ov004_021fdfc4
    ldr r0, _LIT1
    mvn r1, #0x0
    ldr r0, [r0]
    mov r2, #0x3
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x10]
    bl func_ov004_021fdf50
.L_150:
    bl func_ov004_021fa5ec
    ldr r0, _LIT5
    bl func_ov004_021e7744
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293990
_LIT1: .word data_ov004_02293994
_LIT2: .word data_ov004_02209490
_LIT3: .word data_ov004_022094bc
_LIT4: .word data_ov004_022094be
_LIT5: .word func_ov004_021f4138
