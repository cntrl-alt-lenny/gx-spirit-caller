; func_ov004_021e679c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022092e0
        .extern data_ov004_022092e4
        .extern data_ov004_02209328
        .extern data_ov004_02293b20
        .extern func_ov004_021e62cc
        .extern func_ov004_021f8be8
        .extern func_ov004_021ffd28
        .extern func_ov004_021ffd4c
        .extern func_ov004_021ffd70
        .global func_ov004_021e679c
        .arm
func_ov004_021e679c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x20
    bl func_ov004_021ffd4c
    cmp r0, #0x0
    beq .L_20
    mov r0, #0x0
    bl func_ov004_021e62cc
.L_20:
    mov r0, #0x40
    bl func_ov004_021ffd4c
    cmp r0, #0x0
    beq .L_38
    mov r0, #0x1
    bl func_ov004_021e62cc
.L_38:
    mov r0, #0x10
    bl func_ov004_021ffd4c
    cmp r0, #0x0
    beq .L_50
    mov r0, #0x2
    bl func_ov004_021e62cc
.L_50:
    mov r0, #0x80
    bl func_ov004_021ffd4c
    cmp r0, #0x0
    beq .L_68
    mov r0, #0x3
    bl func_ov004_021e62cc
.L_68:
    mov r0, #0x1
    bl func_ov004_021ffd70
    cmp r0, #0x0
    beq .L_128
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrsb r2, [r0, #0x63]
    cmp r2, #0xa
    bge .L_b8
    ldrb r1, [r0, #0x67]
    cmp r1, #0x0
    ldrne r1, _LIT1
    addne sp, sp, #0x4
    ldrneb r1, [r1, r2]
    strneb r1, [r0, #0x60]
    ldmneia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021f8be8
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_b8:
    sub r1, r2, #0xa
    cmp r1, #0x2
    bge .L_118
    cmp r1, #0x0
    bne .L_d8
    ldrb r1, [r0, #0x66]
    cmp r1, #0x0
    beq .L_f0
.L_d8:
    sub r1, r2, #0xa
    cmp r1, #0x1
    bne .L_100
    ldrb r1, [r0, #0x68]
    cmp r1, #0x0
    bne .L_100
.L_f0:
    mov r0, #0x9
    bl func_ov004_021f8be8
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_100:
    ldr r1, _LIT2
    sub r2, r2, #0xa
    ldrb r1, [r1, r2]
    add sp, sp, #0x4
    strb r1, [r0, #0x60]
    ldmia sp!, {pc}
.L_118:
    ldr r1, _LIT3
    sub r2, r2, #0xc
    ldrb r1, [r1, r2]
    strb r1, [r0, #0x60]
.L_128:
    mov r0, #0x2
    bl func_ov004_021ffd4c
    cmp r0, #0x0
    beq .L_18c
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrb r0, [r1, #0x66]
    cmp r0, #0x0
    bne .L_17c
    ldrb r0, [r1, #0x69]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021f8be8
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0x69]
    ldmia sp!, {pc}
.L_17c:
    mov r0, #0x10
    strb r0, [r1, #0x60]
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_18c:
    mov r0, #0x2
    bl func_ov004_021ffd28
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x0
    ldrne r0, [r0]
    strneb r1, [r0, #0x69]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b20
_LIT1: .word data_ov004_02209328
_LIT2: .word data_ov004_022092e4
_LIT3: .word data_ov004_022092e0
