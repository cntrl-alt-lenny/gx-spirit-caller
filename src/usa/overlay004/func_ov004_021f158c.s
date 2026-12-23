; func_ov004_021f158c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0220ab10
        .extern data_ov004_02293968
        .extern data_ov004_02293974
        .extern func_020442d8
        .extern func_0208fe34
        .extern func_02094500
        .extern func_ov004_021e35dc
        .extern func_ov004_021e38fc
        .extern func_ov004_021e39a4
        .extern func_ov004_021e76f4
        .extern func_ov004_021e7730
        .extern func_ov004_021e7744
        .extern func_ov004_021ee8cc
        .extern func_ov004_021ef684
        .extern func_ov004_021f28ec
        .extern func_ov004_021f4e50
        .extern func_ov004_021f5600
        .extern func_ov004_021f5b04
        .extern func_ov004_021f7024
        .extern func_ov004_021f76b4
        .extern func_ov004_021f8360
        .extern func_ov004_021f88a0
        .extern func_ov004_021fdad8
        .extern func_ov004_021feac4
        .extern func_ov004_021fed98
        .extern func_ov004_021ff5d4
        .extern func_ov004_021ff6cc
        .extern func_ov004_022000b0
        .extern func_ov004_02200840
        .global func_ov004_021f158c
        .arm
func_ov004_021f158c:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, pc}
    mov r0, #0x0
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, pc}
    ldr r1, _LIT0
    mov r0, #0x0
    ldr r1, [r1]
    ldr r1, [r1]
    bl func_ov004_02200840
    ldr r1, _LIT0
    mov r0, #0x1
    ldr r1, [r1]
    ldr r1, [r1, #0x3c]
    bl func_ov004_02200840
    mov r5, #0x0
    ldr r4, _LIT0
.L_60:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x18]
    bl func_ov004_022000b0
    add r5, r5, #0x1
    cmp r5, #0x7
    blt .L_60
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x34]
    cmp r0, #0x0
    beq .L_94
    bl func_ov004_022000b0
.L_94:
    bl func_ov004_021f76b4
    mov r0, #0x0
    bl func_ov004_021fed98
    bl func_ov004_021e39a4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x40]
    cmp r0, #0xc
    beq .L_bc
    bl func_ov004_021e35dc
.L_bc:
    bl func_ov004_021f7024
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x8]
    bl func_ov004_021fdad8
    mov r5, #0x0
    ldr r4, _LIT0
.L_d8:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0xc]
    bl func_ov004_021fdad8
    add r5, r5, #0x1
    cmp r5, #0x2
    blt .L_d8
    ldr r0, _LIT1
    ldr r1, _LIT2
    bl func_ov004_021e38fc
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff5d4
    mov r0, #0x0
    mov r1, #0x1d
    bl func_ov004_021ff5d4
    ldr r2, _LIT3
    mov r1, #0x0
    ldr r0, _LIT4
    str r1, [r2]
    str r1, [r0]
    ldr r3, _LIT5
    ldr r0, _LIT0
    ldrh r2, [r3]
    and r2, r2, #0x43
    orr r2, r2, #0xe10
    strh r2, [r3]
    ldr r0, [r0]
    ldrb r0, [r0, #0x40]
    cmp r0, #0xd
    addls pc, pc, r0, lsl #0x2
    b .L_2d0
    b .L_190
    b .L_190
    b .L_2d0
    b .L_2d0
    b .L_1ac
    b .L_1ac
    b .L_1ac
    b .L_2d0
    b .L_2d0
    b .L_1ac
    b .L_1ac
    b .L_1dc
    b .L_274
    b .L_288
.L_190:
    bl func_ov004_021e76f4
    mov r0, #0x2
    mov r1, #0x0
    bl func_ov004_021e7730
    ldr r0, _LIT6
    bl func_ov004_021e7744
    b .L_2d0
.L_1ac:
    sub r4, r0, #0x4
    cmp r0, #0x9
    subcs r4, r4, #0x2
    mov r0, #0x2
    mov r1, #0x0
    bl func_ov004_021e7730
    mov r0, r4
    mov r1, #0x0
    bl func_ov004_021e76f4
    ldr r0, _LIT7
    bl func_ov004_021e7744
    b .L_2d0
.L_1dc:
    bl func_ov004_021f88a0
    mov r4, r0
    add r0, r4, #0xf0
    bl func_020442d8
    strb r0, [r4, #0xd0]
    ldrb r0, [r4, #0xf5]
    cmp r0, #0x0
    beq .L_234
    add r0, r4, #0xc0
    mov r1, #0x0
    mov r2, #0x4
    bl func_02094500
    add r0, r4, #0xc4
    mov r1, #0x0
    mov r2, #0x4
    bl func_02094500
    add r0, r4, #0xf0
    mov r1, #0x0
    mov r2, #0x4
    bl func_02094500
    mov r0, #0x0
    strb r0, [r4, #0xd0]
.L_234:
    ldrb r0, [r4, #0xf6]
    cmp r0, #0x0
    beq .L_250
    add r0, r4, #0xc8
    mov r1, #0x0
    mov r2, #0x8
    bl func_02094500
.L_250:
    mov r0, #0x2
    mov r1, #0x0
    bl func_ov004_021e7730
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e76f4
    ldr r0, _LIT8
    bl func_ov004_021e7744
    b .L_2d0
.L_274:
    mov r0, r1
    bl func_ov004_021e7730
    ldr r0, _LIT9
    bl func_ov004_021e7744
    b .L_2d0
.L_288:
    ldr r0, _LIT10
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_2b0
    mov r0, #0x2
    mov r1, #0x1
    bl func_ov004_021e7730
    ldr r0, _LIT11
    bl func_ov004_021e7744
    b .L_2d0
.L_2b0:
    bl func_ov004_021f88a0
    ldrb r0, [r0, #0xf4]
    bl func_ov004_021f8360
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7730
    ldr r0, _LIT12
    bl func_ov004_021e7744
.L_2d0:
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293974
_LIT1: .word data_ov004_0220ab10
_LIT2: .word func_0208fe34
_LIT3: .word 0x04000010
_LIT4: .word 0x04000018
_LIT5: .word 0x0400000c
_LIT6: .word func_ov004_021ee8cc
_LIT7: .word func_ov004_021ef684
_LIT8: .word func_ov004_021f5b04
_LIT9: .word func_ov004_021f28ec
_LIT10: .word data_ov004_02293968
_LIT11: .word func_ov004_021f4e50
_LIT12: .word func_ov004_021f5600
