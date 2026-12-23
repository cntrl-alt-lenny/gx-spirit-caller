; func_ov004_021fb6f4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0220b048
        .extern data_ov004_0220b06c
        .extern data_ov004_02293a04
        .extern data_ov004_02293a08
        .extern func_ov004_021fb844
        .extern func_ov004_021fc1e4
        .extern func_ov004_021fc220
        .extern func_ov004_021fc348
        .extern func_ov004_021fc384
        .extern func_ov004_021fc9d0
        .global func_ov004_021fb6f4
        .arm
func_ov004_021fb6f4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r2, [r0, #0x40]
    cmp r2, #0x1
    bne .L_44
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    ldr r1, _LIT2
    mov r0, #0x8000000
    blx r2
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_44:
    ldr r0, _LIT1
    ldr r3, [r0]
    cmp r3, #0x0
    beq .L_60
    ldr r1, _LIT3
    mov r0, #0x8000000
    blx r3
.L_60:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x40]
    cmp r0, #0x6
    beq .L_98
    cmp r0, #0x5
    beq .L_98
    cmp r0, #0x4
    beq .L_98
    mov r0, #0x3
    bl func_ov004_021fc9d0
    bl func_ov004_021fb844
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_98:
    mov r0, #0x3
    bl func_ov004_021fc9d0
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x44]
    cmp r0, #0x5
    addls pc, pc, r0, lsl #0x2
    b .L_138
    b .L_124
    b .L_ec
    b .L_108
    b .L_d0
    b .L_124
    b .L_ec
.L_d0:
    bl func_ov004_021fc220
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021fb844
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_ec:
    bl func_ov004_021fc1e4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021fb844
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_108:
    bl func_ov004_021fc384
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021fb844
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_124:
    bl func_ov004_021fc348
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021fb844
.L_138:
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a08
_LIT1: .word data_ov004_02293a04
_LIT2: .word data_ov004_0220b048
_LIT3: .word data_ov004_0220b06c
