; func_ov004_021ede84 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293958
        .extern func_ov004_021e3620
        .extern func_ov004_021e76cc
        .extern func_ov004_022004e0
        .global func_ov004_021ede84
        .arm
func_ov004_021ede84:
    stmdb sp!, {lr}
    sub sp, sp, #0xc
    add r0, sp, #0x0
    add r1, sp, #0x4
    bl func_ov004_021e76cc
    ldr r0, [sp, #0x4]
    cmp r0, #0x1
    bne .L_30
    mov r0, #0x35
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3620
.L_30:
    add r0, sp, #0x0
    add r1, sp, #0x4
    bl func_ov004_021e76cc
    ldr r0, [sp]
    cmp r0, #0x0
    bne .L_68
    ldr r0, _LIT0
    add sp, sp, #0xc
    ldr r0, [r0]
    ldrb r0, [r0, #0x8]
    cmp r0, #0x0
    movne r0, #0x1
    moveq r0, #0x0
    ldmia sp!, {pc}
.L_68:
    ldr r0, [sp, #0x4]
    cmp r0, #0x1
    bne .L_90
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x8]
    cmp r0, #0x0
    addeq sp, sp, #0xc
    moveq r0, #0x0
    ldmeqia sp!, {pc}
.L_90:
    ldr r0, _LIT0
    mov r1, #0x20
    ldr r0, [r0]
    add r0, r0, #0x8
    bl func_ov004_022004e0
    cmp r0, #0x10
    bgt .L_f0
    cmp r0, #0xa
    blt .L_d0
    cmp r0, #0xa
    beq .L_11c
    cmp r0, #0xd
    beq .L_110
    cmp r0, #0x10
    beq .L_110
    b .L_18c
.L_d0:
    cmp r0, #0x0
    bgt .L_e4
    cmp r0, #0x0
    beq .L_110
    b .L_18c
.L_e4:
    cmp r0, #0x5
    beq .L_110
    b .L_18c
.L_f0:
    cmp r0, #0x1a
    bgt .L_104
    cmp r0, #0x1a
    beq .L_11c
    b .L_18c
.L_104:
    cmp r0, #0x20
    beq .L_11c
    b .L_18c
.L_110:
    add sp, sp, #0xc
    mov r0, #0x1
    ldmia sp!, {pc}
.L_11c:
    cmp r0, #0x0
    mov r3, #0x0
    ble .L_180
    ldr r1, _LIT0
    ldr r1, [r1]
.L_130:
    ldrb r2, [r1, #0x8]
    cmp r2, #0x30
    bcc .L_144
    cmp r2, #0x39
    bls .L_170
.L_144:
    cmp r2, #0x41
    bcc .L_154
    cmp r2, #0x46
    bls .L_170
.L_154:
    cmp r2, #0x61
    bcc .L_164
    cmp r2, #0x66
    bls .L_170
.L_164:
    add sp, sp, #0xc
    mov r0, #0x0
    ldmia sp!, {pc}
.L_170:
    add r3, r3, #0x1
    cmp r3, r0
    add r1, r1, #0x1
    blt .L_130
.L_180:
    add sp, sp, #0xc
    mov r0, #0x1
    ldmia sp!, {pc}
.L_18c:
    mov r0, #0x0
    add sp, sp, #0xc
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293958
