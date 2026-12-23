; func_ov004_021e60b8 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02209150
        .extern data_ov004_022938c0
        .extern func_ov004_021e618c
        .extern func_ov004_021f8988
        .global func_ov004_021e60b8
        .arm
func_ov004_021e60b8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    ldr r2, _LIT1
    ldr r3, [r1]
    ldrsb ip, [r3, #0x63]
    add r2, r2, ip, lsl #0x2
    ldrsb r2, [r0, r2]
    strb r2, [r3, #0x63]
    ldr r1, [r1]
    ldrsb r2, [r1, #0x63]
    cmp r2, #0xd
    bne .L_4c
    cmp r0, #0x1
    beq .L_44
    cmp r0, #0x3
    bne .L_4c
.L_44:
    strb ip, [r1, #0x64]
    b .L_b8
.L_4c:
    mvn r0, #0x0
    cmp r2, r0
    bne .L_84
    ldrsb r0, [r1, #0x64]
    cmp r0, #0x1
    beq .L_6c
    cmp r0, #0xa
    bne .L_78
.L_6c:
    mov r0, #0xa
    strb r0, [r1, #0x63]
    b .L_b8
.L_78:
    mov r0, #0xb
    strb r0, [r1, #0x63]
    b .L_b8
.L_84:
    mvn r0, #0x1
    cmp r2, r0
    bne .L_b8
    ldrsb r0, [r1, #0x64]
    cmp r0, #0x1
    beq .L_a4
    cmp r0, #0xa
    bne .L_b0
.L_a4:
    mov r0, #0x1
    strb r0, [r1, #0x63]
    b .L_b8
.L_b0:
    mov r0, #0x2
    strb r0, [r1, #0x63]
.L_b8:
    bl func_ov004_021e618c
    mov r0, #0x8
    bl func_ov004_021f8988
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022938c0
_LIT1: .word data_ov004_02209150
