; func_ov004_021efa98 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02209358
        .extern data_ov004_02209360
        .extern data_ov004_02209368
        .extern data_ov004_0220936a
        .extern data_ov004_0220aad4
        .extern data_ov004_022938fc
        .extern data_ov004_02293960
        .extern func_020aecb0
        .extern func_ov004_021e3710
        .extern func_ov004_021e76bc
        .extern func_ov004_021e76cc
        .extern func_ov004_021e7cf0
        .extern func_ov004_021feb4c
        .extern func_ov004_021fec2c
        .extern func_ov004_021fec64
        .extern func_ov004_021fef2c
        .global func_ov004_021efa98
        .arm
func_ov004_021efa98:
    stmdb sp!, {r4, r5, r6, lr}
    sub sp, sp, #0x28
    add r1, sp, #0x10
    mov r0, #0x0
    bl func_ov004_021e76cc
    ldr r0, _LIT0
    ldr r1, _LIT1
    ldr r0, [r0]
    cmp r0, r1
    movge r4, #0x0
    bge .L_25c
    ldr r1, _LIT2
    cmp r0, r1
    movge r4, #0x2
    bge .L_25c
    ldr r1, _LIT3
    cmp r0, r1
    movge r4, #0x13
    bge .L_25c
    ldr r1, _LIT4
    cmp r0, r1
    movge r4, #0x2
    bge .L_25c
    ldr r1, _LIT5
    cmp r0, r1
    movge r4, #0x12
    bge .L_25c
    ldr r1, _LIT6
    cmp r0, r1
    movge r4, #0x2
    bge .L_25c
    ldr r1, _LIT7
    cmp r0, r1
    movge r4, #0x3
    bge .L_25c
    ldr r1, _LIT8
    cmp r0, r1
    movge r4, #0x2
    bge .L_25c
    ldr r1, _LIT9
    cmp r0, r1
    movge r4, #0x0
    bge .L_25c
    ldr r1, _LIT10
    cmp r0, r1
    movge r4, #0x13
    bge .L_25c
    ldr r1, _LIT11
    cmp r0, r1
    movge r4, #0x0
    bge .L_25c
    ldr r1, _LIT12
    cmp r0, r1
    movge r4, #0x7
    bge .L_25c
    ldr r1, _LIT13
    cmp r0, r1
    movge r4, #0x5
    bge .L_25c
    ldr r1, _LIT14
    cmp r0, r1
    movge r4, #0x0
    bge .L_25c
    ldr r1, _LIT15
    cmp r0, r1
    blt .L_11c
    ldr r0, [sp, #0x10]
    cmp r0, #0x2
    moveq r4, #0x5
    movne r4, #0x7
    b .L_25c
.L_11c:
    ldr r1, _LIT16
    cmp r0, r1
    movge r4, #0x0
    bge .L_25c
    ldr r1, _LIT17
    cmp r0, r1
    blt .L_14c
    ldr r0, [sp, #0x10]
    cmp r0, #0x2
    moveq r4, #0x5
    movne r4, #0x8
    b .L_25c
.L_14c:
    ldr r1, _LIT18
    cmp r0, r1
    movge r4, #0x9
    bge .L_25c
    ldr r1, _LIT19
    cmp r0, r1
    movge r4, #0x5
    bge .L_25c
    ldr r1, _LIT20
    cmp r0, r1
    movge r4, #0x0
    bge .L_25c
    ldr r1, _LIT21
    cmp r0, r1
    movge r4, #0x14
    bge .L_25c
    ldr r1, _LIT22
    cmp r0, r1
    movge r4, #0x15
    bge .L_25c
    ldr r1, _LIT23
    cmp r0, r1
    movge r4, #0x4
    bge .L_25c
    ldr r1, _LIT24
    cmp r0, r1
    movge r4, #0x0
    bge .L_25c
    ldr r1, _LIT25
    cmp r0, r1
    movge r4, #0xa
    bge .L_25c
    ldr r1, _LIT26
    cmp r0, r1
    movge r4, #0x16
    bge .L_25c
    ldr r1, _LIT27
    cmp r0, r1
    movge r4, #0x0
    bge .L_25c
    ldr r1, _LIT28
    cmp r0, r1
    movge r4, #0xb
    bge .L_25c
    ldr r1, _LIT29
    cmp r0, r1
    movge r4, #0x0
    bge .L_25c
    ldr r1, _LIT30
    cmp r0, r1
    movge r4, #0xb
    bge .L_25c
    ldr r1, _LIT31
    cmp r0, r1
    movge r4, #0x0
    bge .L_25c
    ldr r1, _LIT32
    cmp r0, r1
    movge r4, #0x2
    bge .L_25c
    ldr r1, _LIT33
    cmp r0, r1
    movge r4, #0x0
    bge .L_25c
    ldr r1, _LIT34
    cmp r0, r1
    movge r4, #0x2
    movlt r4, #0x0
.L_25c:
    bl func_ov004_021e76bc
    mov r2, r0
    ldr r1, _LIT35
    mov r0, #0x0
    ldrb r1, [r1, r2]
    bl func_ov004_021fef2c
    ldr r1, _LIT36
    mov r5, r0
    ldr r0, [r1]
    mov r1, r4
    bl func_ov004_021e7cf0
    ldr r1, _LIT0
    mov r4, r0
    ldr r1, [r1]
    ldr r2, _LIT37
    rsb r3, r1, #0x0
    add r0, sp, #0x14
    mov r1, #0x8
    bl func_020aecb0
    bl func_ov004_021e76bc
    mov r1, r0, lsl #0x2
    ldr r0, _LIT38
    ldrh r6, [r0, r1]
    bl func_ov004_021e76bc
    mov r1, r0, lsl #0x2
    ldr r0, _LIT39
    mov ip, #0xa
    ldrh r1, [r0, r1]
    add r3, sp, #0x14
    mov r0, #0x0
    str ip, [sp]
    str r3, [sp, #0x4]
    str r0, [sp, #0x8]
    mov r2, r6
    mov r0, r5
    mov r3, #0x2
    bl func_ov004_021fec64
    bl func_ov004_021e3710
    ldr r3, _LIT40
    mov r1, #0x2
    ldrh r2, [r3, #0x6]
    str r2, [sp]
    str r1, [sp, #0x4]
    str r0, [sp, #0x8]
    str r4, [sp, #0xc]
    ldrh r1, [r3]
    ldrh r2, [r3, #0x2]
    ldrh r3, [r3, #0x4]
    mov r0, r5
    bl func_ov004_021fec2c
    mov r0, r5
    bl func_ov004_021feb4c
    add sp, sp, #0x28
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_02293960
_LIT1: .word 0xffffb17d
_LIT2: .word 0xffffb17c
_LIT3: .word 0xffffb17b
_LIT4: .word 0xffffb175
_LIT5: .word 0xffffb174
_LIT6: .word 0xffffb173
_LIT7: .word 0xffffb172
_LIT8: .word 0xffffadf9
_LIT9: .word 0xffffa629
_LIT10: .word 0xffffa241
_LIT11: .word 0xffff3cb1
_LIT12: .word 0xffff3cae
_LIT13: .word 0xffff3cad
_LIT14: .word 0xffff3c4e
_LIT15: .word 0xffff3c4d
_LIT16: .word 0xffff3866
_LIT17: .word 0xffff3865
_LIT18: .word 0xffff3862
_LIT19: .word 0xffff3861
_LIT20: .word 0xffff3801
_LIT21: .word 0xffff379d
_LIT22: .word 0xffff379a
_LIT23: .word 0xffff3799
_LIT24: .word 0xffff34e1
_LIT25: .word 0xffff34de
_LIT26: .word 0xffff34dd
_LIT27: .word 0xffff347d
_LIT28: .word 0xffff3479
_LIT29: .word 0xffff3419
_LIT30: .word 0xffff3415
_LIT31: .word 0xffff33b5
_LIT32: .word 0xffff3351
_LIT33: .word 0xffff30f9
_LIT34: .word 0xffff2fcd
_LIT35: .word data_ov004_02209358
_LIT36: .word data_ov004_022938fc
_LIT37: .word data_ov004_0220aad4
_LIT38: .word data_ov004_0220936a
_LIT39: .word data_ov004_02209368
_LIT40: .word data_ov004_02209360
