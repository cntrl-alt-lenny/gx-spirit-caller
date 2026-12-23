; func_ov004_021f43c8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022096f0
        .extern data_ov004_0220971c
        .extern data_ov004_0220971e
        .extern data_ov004_02293bf0
        .extern data_ov004_02293bf4
        .extern func_ov004_021e7958
        .extern func_ov004_021f4398
        .extern func_ov004_021f8254
        .extern func_ov004_021f8be8
        .extern func_ov004_021fa838
        .extern func_ov004_021fa84c
        .extern func_ov004_021fe1b0
        .extern func_ov004_021fe224
        .extern func_ov004_021fe478
        .extern func_ov004_021fe484
        .extern func_ov004_021fe828
        .global func_ov004_021f43c8
        .arm
func_ov004_021f43c8:
    stmdb sp!, {r4, lr}
    ldr r0, _LIT0
    ldrb r0, [r0]
    sub r4, r0, #0x4
    bl func_ov004_021fa838
    cmp r0, #0x0
    beq .L_d4
    cmp r0, #0x1
    ldmneia sp!, {r4, pc}
    mov r0, #0xe
    bl func_ov004_021f8be8
    mov r0, r4
    bl func_ov004_021f8254
    ldr r0, _LIT1
    mov r1, #0x0
    ldr r0, [r0]
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x4]
    bl func_ov004_021fe478
    ldr r1, _LIT2
    mov r2, r0
    ldrb r1, [r1, #0x3]
    mov r0, #0x0
    bl func_ov004_021fe828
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
    bl func_ov004_021fe224
    ldr r0, _LIT1
    mvn r1, #0x0
    ldr r0, [r0]
    mov r2, #0x3
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x4]
    bl func_ov004_021fe1b0
    ldr r0, _LIT1
    ldr r0, [r0]
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x10]
    bl func_ov004_021fe484
    mov r1, #0x0
    ldr r0, _LIT1
    ldr r0, [r0]
    add r0, r0, r4, lsl #0x2
    str r1, [r0, #0x10]
    b .L_150
.L_d4:
    mov r0, #0x7
    bl func_ov004_021f8be8
    ldr r0, _LIT1
    mov r1, #0x0
    ldr r0, [r0]
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x10]
    bl func_ov004_021fe478
    mov r2, r0
    mov r0, #0x0
    mov r1, #0x11
    bl func_ov004_021fe828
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
    bl func_ov004_021fe224
    ldr r0, _LIT1
    mvn r1, #0x0
    ldr r0, [r0]
    mov r2, #0x3
    add r0, r0, r4, lsl #0x2
    ldr r0, [r0, #0x10]
    bl func_ov004_021fe1b0
.L_150:
    bl func_ov004_021fa84c
    ldr r0, _LIT5
    bl func_ov004_021e7958
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293bf0
_LIT1: .word data_ov004_02293bf4
_LIT2: .word data_ov004_022096f0
_LIT3: .word data_ov004_0220971c
_LIT4: .word data_ov004_0220971e
_LIT5: .word func_ov004_021f4398
