; func_ov004_021fc668 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220b3d0
        .extern data_ov004_0220b418
        .extern data_ov004_02293c64
        .extern data_ov004_02293c68
        .extern func_020a037c
        .extern func_ov004_021fc620
        .extern func_ov004_021fcc10
        .extern func_ov004_021fcc30
        .global func_ov004_021fc668
        .arm
func_ov004_021fc668:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldrh r1, [r0, #0x2]
    cmp r1, #0x0
    beq .L_2c
    mov r0, r1
    bl func_ov004_021fcc10
    mov r0, #0x9
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_2c:
    ldrh r2, [r0, #0x4]
    sub r0, r2, #0xa
    cmp r0, #0x3
    addls pc, pc, r0, lsl #0x2
    b .L_120
    b .L_50
    b .L_140
    b .L_120
    b .L_120
.L_50:
    ldr r0, _LIT0
    ldr r1, [r0]
    ldr r0, [r1, #0x44]
    cmp r0, #0x2
    bne .L_bc
    ldr r0, [r1, #0x40]
    cmp r0, #0x4
    bne .L_ac
    bl func_ov004_021fc620
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    beq .L_9c
    ldr r1, _LIT2
    mov r0, #0x8000000
    blx r2
.L_9c:
    mov r0, #0x9
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_ac:
    cmp r0, #0x6
    bne .L_110
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_bc:
    cmp r0, #0x4
    bne .L_110
    ldr r0, _LIT3
    mov ip, #0x1
    add r0, r1, r0
    mov r1, #0xd
    mov r2, #0x7
    mov r3, #0x44
    str ip, [sp]
    bl func_020a037c
    cmp r0, #0x0
    beq .L_100
    bl func_ov004_021fcc10
    mov r0, #0x9
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_100:
    mov r0, #0x5
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_110:
    mov r0, #0x4
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_120:
    ldr r0, _LIT1
    ldr r3, [r0]
    cmp r3, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    ldr r1, _LIT4
    mov r0, #0x8000000
    blx r3
.L_140:
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c68
_LIT1: .word data_ov004_02293c64
_LIT2: .word data_ov004_0220b418
_LIT3: .word 0x000013e0
_LIT4: .word data_ov004_0220b3d0
