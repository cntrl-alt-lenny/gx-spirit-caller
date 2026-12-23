; func_ov004_021e4c10 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02208db0
        .extern data_ov004_02208ddc
        .extern data_ov004_0220a3f4
        .extern data_ov004_022938bc
        .extern func_ov004_021e429c
        .extern func_ov004_021e48d8
        .extern func_ov004_021e5094
        .extern func_ov004_021e50cc
        .extern func_ov004_021f8988
        .extern func_ov004_021ffac8
        .extern func_ov004_021ffaec
        .extern func_ov004_021ffb10
        .global func_ov004_021e4c10
        .arm
func_ov004_021e4c10:
    stmdb sp!, {r4, lr}
    mov r0, #0x20
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_1c
    mov r0, #0x0
    bl func_ov004_021e429c
.L_1c:
    mov r0, #0x40
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_34
    mov r0, #0x1
    bl func_ov004_021e429c
.L_34:
    mov r0, #0x10
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_4c
    mov r0, #0x2
    bl func_ov004_021e429c
.L_4c:
    mov r0, #0x80
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_64
    mov r0, #0x3
    bl func_ov004_021e429c
.L_64:
    mov r0, #0x1
    bl func_ov004_021ffb10
    cmp r0, #0x0
    beq .L_17c
    ldr r2, _LIT0
    ldr r0, [r2]
    add r1, r0, #0x100
    ldrsb r4, [r1, #0x21]
    cmp r4, #0x2f
    bge .L_d4
    ldrb r1, [r0, #0x124]
    cmp r1, #0x0
    bne .L_a4
    mov r0, #0x9
    bl func_ov004_021f8988
    ldmia sp!, {r4, pc}
.L_a4:
    ldrb r3, [r0, #0x11d]
    ldr r1, _LIT1
    ldr r1, [r1, r3, lsl #0x2]
    ldrb r1, [r1, r4]
    strb r1, [r0, #0x11c]
    ldr r0, [r2]
    ldrb r0, [r0, #0x11d]
    cmp r0, #0x1
    ldmneia sp!, {r4, pc}
    mov r0, #0x0
    bl func_ov004_021e48d8
    ldmia sp!, {r4, pc}
.L_d4:
    sub r1, r4, #0x2f
    cmp r1, #0x4
    bge .L_16c
    cmp r1, #0x3
    addls pc, pc, r1, lsl #0x2
    b .L_13c
    b .L_fc
    b .L_104
    b .L_10c
    b .L_124
.L_fc:
    bl func_ov004_021e50cc
    ldmia sp!, {r4, pc}
.L_104:
    bl func_ov004_021e5094
    ldmia sp!, {r4, pc}
.L_10c:
    ldrb r1, [r0, #0x124]
    cmp r1, #0x0
    bne .L_13c
    mov r0, #0x9
    bl func_ov004_021f8988
    ldmia sp!, {r4, pc}
.L_124:
    ldrb r1, [r0, #0x123]
    cmp r1, #0x0
    bne .L_13c
    mov r0, #0x9
    bl func_ov004_021f8988
    ldmia sp!, {r4, pc}
.L_13c:
    ldrb r0, [r0, #0x11d]
    cmp r0, #0x1
    bne .L_150
    mov r0, #0x0
    bl func_ov004_021e48d8
.L_150:
    ldr r1, _LIT2
    sub r2, r4, #0x2f
    ldr r0, _LIT0
    ldrb r1, [r1, r2]
    ldr r0, [r0]
    strb r1, [r0, #0x11c]
    ldmia sp!, {r4, pc}
.L_16c:
    ldr r1, _LIT3
    sub r2, r4, #0x33
    ldrb r1, [r1, r2]
    strb r1, [r0, #0x11c]
.L_17c:
    mov r0, #0x2
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_1d4
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrb r0, [r1, #0x123]
    cmp r0, #0x0
    bne .L_1c8
    ldrb r0, [r1, #0x125]
    cmp r0, #0x0
    ldmneia sp!, {r4, pc}
    mov r0, #0x9
    bl func_ov004_021f8988
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r0, [r0]
    strb r1, [r0, #0x125]
    ldmia sp!, {r4, pc}
.L_1c8:
    mov r0, #0x80
    strb r0, [r1, #0x11c]
    b .L_1f0
.L_1d4:
    mov r0, #0x2
    bl func_ov004_021ffac8
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x0
    ldrne r0, [r0]
    strneb r1, [r0, #0x125]
.L_1f0:
    mov r0, #0x400
    bl func_ov004_021ffb10
    cmp r0, #0x0
    beq .L_204
    bl func_ov004_021e50cc
.L_204:
    mov r0, #0x800
    bl func_ov004_021ffb10
    cmp r0, #0x0
    ldmeqia sp!, {r4, pc}
    bl func_ov004_021e5094
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022938bc
_LIT1: .word data_ov004_0220a3f4
_LIT2: .word data_ov004_02208ddc
_LIT3: .word data_ov004_02208db0
