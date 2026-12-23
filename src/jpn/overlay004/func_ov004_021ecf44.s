; func_ov004_021ecf44 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0229394c
        .extern data_ov004_02293954
        .extern func_ov004_021e343c
        .extern func_ov004_021e35dc
        .extern func_ov004_021e39a4
        .extern func_ov004_021e76f4
        .extern func_ov004_021e7730
        .extern func_ov004_021e7744
        .extern func_ov004_021ee8cc
        .extern func_ov004_021f3fdc
        .extern func_ov004_021f5600
        .extern func_ov004_021f60b8
        .extern func_ov004_021f7024
        .extern func_ov004_021f76b4
        .extern func_ov004_021f7cac
        .extern func_ov004_021f8360
        .extern func_ov004_021f8840
        .extern func_ov004_021f88a0
        .extern func_ov004_021fdad8
        .extern func_ov004_021feac4
        .extern func_ov004_021fedc4
        .extern func_ov004_021ff5d4
        .extern func_ov004_021ff6cc
        .extern func_ov004_022000b0
        .extern func_ov004_02200840
        .global func_ov004_021ecf44
        .arm
func_ov004_021ecf44:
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
    bl func_ov004_021e343c
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    ldr r1, _LIT0
    mov r0, #0x1
    ldr r1, [r1]
    ldr r1, [r1, #0x3c]
    bl func_ov004_02200840
    mov r5, #0x0
    ldr r4, _LIT0
.L_5c:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x10]
    cmp r0, #0x0
    beq .L_74
    bl func_ov004_022000b0
.L_74:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x24]
    cmp r0, #0x0
    beq .L_8c
    bl func_ov004_022000b0
.L_8c:
    add r5, r5, #0x1
    cmp r5, #0x5
    blt .L_5c
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0xc]
    bl func_ov004_021fedc4
    bl func_ov004_021f76b4
    bl func_ov004_021e39a4
    bl func_ov004_021e35dc
    bl func_ov004_021f7024
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x4]
    bl func_ov004_021fdad8
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x8]
    bl func_ov004_021fdad8
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff5d4
    mov r0, #0x0
    mov r1, #0x1d
    bl func_ov004_021ff5d4
    mov r2, #0x0
    ldr r1, _LIT1
    ldr r0, _LIT2
    str r2, [r1]
    str r2, [r0]
    ldr r0, _LIT0
    ldr r2, [r0]
    ldrb r0, [r2, #0x54]
    cmp r0, #0x0
    bne .L_140
    bl func_ov004_021f7cac
    bl func_ov004_021f88a0
    ldrb r0, [r0, #0xf4]
    bl func_ov004_021f8360
    mov r0, #0x2
    mov r1, #0x0
    bl func_ov004_021e7730
    ldr r0, _LIT3
    bl func_ov004_021e7744
    b .L_1f4
.L_140:
    ldr r0, _LIT4
    ldrb r0, [r0]
    cmp r0, #0x4
    bne .L_16c
    bl func_ov004_021f7cac
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7730
    ldr r0, _LIT5
    bl func_ov004_021e7744
    b .L_1f4
.L_16c:
    ldrb r1, [r2, #0x52]
    ldr r2, [r2]
    mov r0, #0x2a
    mla r0, r1, r0, r2
    bl func_ov004_021f8840
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e7730
    ldr r1, _LIT0
    mov r0, #0x2a
    ldr r2, [r1]
    ldrb r1, [r2, #0x52]
    ldr r2, [r2]
    mla r0, r1, r0, r2
    ldrb r0, [r0, #0x28]
    cmp r0, #0x0
    beq .L_1d4
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7730
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021e76f4
    ldr r0, _LIT6
    bl func_ov004_021e7744
    b .L_1f4
.L_1d4:
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7730
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e76f4
    ldr r0, _LIT7
    bl func_ov004_021e7744
.L_1f4:
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293954
_LIT1: .word 0x04000010
_LIT2: .word 0x04000018
_LIT3: .word func_ov004_021f5600
_LIT4: .word data_ov004_0229394c
_LIT5: .word func_ov004_021f3fdc
_LIT6: .word func_ov004_021ee8cc
_LIT7: .word func_ov004_021f60b8
