; func_ov004_021f0530 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022093a8
        .extern data_ov004_02293964
        .extern data_ov004_0229396c
        .extern data_ov004_02293970
        .extern func_0208bcf8
        .extern func_ov004_021f05fc
        .extern func_ov004_021f88a0
        .global func_ov004_021f0530
        .arm
func_ov004_021f0530:
    stmdb sp!, {r4, lr}
    ldr r0, _LIT0
    ldrb r0, [r0]
    add r0, r0, #0xf5
    and r0, r0, #0xff
    cmp r0, #0x2
    bhi .L_24
    bl func_ov004_021f05fc
    ldmia sp!, {r4, pc}
.L_24:
    bl func_ov004_021f88a0
    ldr r1, _LIT1
    mov r4, r0
    ldrh r0, [r1]
    mov r1, #0x1d
    bl func_0208bcf8
    ldr r1, _LIT2
    ldrb r1, [r1]
    add r2, r1, r0
    cmp r2, #0x2
    beq .L_5c
    cmp r2, #0x6
    beq .L_80
    b .L_a4
.L_5c:
    ldrb r0, [r4, #0xf5]
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x2
    strneb r1, [r0]
    ldreq r0, _LIT0
    moveq r1, #0x3
    streqb r1, [r0]
    b .L_b4
.L_80:
    ldrb r0, [r4, #0xf6]
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x7
    strneb r1, [r0]
    ldreq r0, _LIT0
    moveq r1, #0x8
    streqb r1, [r0]
    b .L_b4
.L_a4:
    ldr r1, _LIT3
    ldr r0, _LIT0
    ldrb r1, [r1, r2]
    strb r1, [r0]
.L_b4:
    bl func_ov004_021f05fc
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293964
_LIT1: .word data_ov004_02293970
_LIT2: .word data_ov004_0229396c
_LIT3: .word data_ov004_022093a8
