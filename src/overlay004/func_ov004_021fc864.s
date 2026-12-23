; func_ov004_021fc864 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220b3d0
        .extern data_ov004_0220b448
        .extern data_ov004_0220b474
        .extern data_ov004_02293c64
        .extern data_ov004_02293c68
        .extern func_0209e91c
        .extern func_ov004_021fc7c4
        .extern func_ov004_021fcc10
        .extern func_ov004_021fcc30
        .global func_ov004_021fc864
        .arm
func_ov004_021fc864:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r5, r0
    ldrh r2, [r5, #0x10]
    mov r1, #0x1
    ldrh r0, [r5, #0x2]
    mov r1, r1, lsl r2
    mov r1, r1, lsl #0x10
    cmp r0, #0x0
    mov r4, r1, lsr #0x10
    beq .L_40
    bl func_ov004_021fcc10
    mov r0, #0x9
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_40:
    ldrh ip, [r5, #0x8]
    cmp ip, #0x7
    bgt .L_7c
    cmp ip, #0x7
    bge .L_88
    cmp ip, #0x2
    bgt .L_16c
    cmp ip, #0x0
    blt .L_16c
    cmp ip, #0x0
    beq .L_14c
    cmp ip, #0x2
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    b .L_16c
.L_7c:
    cmp ip, #0x9
    beq .L_110
    b .L_16c
.L_88:
    ldr r0, _LIT0
    ldr r3, [r0]
    cmp r3, #0x0
    beq .L_a4
    ldr r1, _LIT1
    mov r0, #0x8000000
    blx r3
.L_a4:
    ldr r0, _LIT2
    ldr r0, [r0]
    ldr r1, [r0, #0x4c]
    cmp r1, #0x0
    beq .L_f4
    mov r0, r5
    blx r1
    cmp r0, #0x0
    bne .L_f4
    ldrh r1, [r5, #0x10]
    mov r0, #0x0
    bl func_0209e91c
    cmp r0, #0x2
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    bl func_ov004_021fcc10
    mov r0, #0x9
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_f4:
    ldr r0, _LIT2
    add sp, sp, #0x4
    ldr r1, [r0]
    ldrh r0, [r1, #0x52]
    orr r0, r0, r4
    strh r0, [r1, #0x52]
    ldmia sp!, {r4, r5, pc}
.L_110:
    ldr r0, _LIT0
    ldr r3, [r0]
    cmp r3, #0x0
    beq .L_12c
    ldr r1, _LIT3
    mov r0, #0x8000000
    blx r3
.L_12c:
    ldr r0, _LIT2
    mvn r1, r4
    ldr r2, [r0]
    add sp, sp, #0x4
    ldrh r0, [r2, #0x52]
    and r0, r0, r1
    strh r0, [r2, #0x52]
    ldmia sp!, {r4, r5, pc}
.L_14c:
    bl func_ov004_021fc7c4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, pc}
    mov r0, #0x9
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_16c:
    ldr r0, _LIT0
    ldr r3, [r0]
    cmp r3, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    ldr r1, _LIT4
    mov r2, ip
    mov r0, #0x8000000
    blx r3
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293c64
_LIT1: .word data_ov004_0220b448
_LIT2: .word data_ov004_02293c68
_LIT3: .word data_ov004_0220b474
_LIT4: .word data_ov004_0220b3d0
