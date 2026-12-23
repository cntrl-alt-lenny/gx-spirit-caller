; func_ov004_021f7e28 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209894
        .extern data_ov004_02293c2c
        .extern func_0209448c
        .extern func_0209e308
        .extern func_0209e788
        .extern func_0209f070
        .extern func_ov004_021f7c54
        .extern func_ov004_021f7de8
        .global func_ov004_021f7e28
        .arm
func_ov004_021f7e28:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r0, #0x0
    ldr r1, [r1]
    mov r2, #0x348
    add r1, r1, #0x1300
    bl func_0209448c
    ldr r0, _LIT0
    ldr r1, _LIT1
    ldr r0, [r0]
    mov r2, #0x3
    bl func_0209f070
    cmp r0, #0x2
    addne sp, sp, #0x4
    movne r0, #0x0
    ldmneia sp!, {r4, r5, pc}
.L_44:
    ldr r1, _LIT0
    ldr r0, _LIT2
    ldr r1, [r1]
    add r0, r1, r0
    bl func_0209e788
    ldr r0, _LIT0
    ldr r5, [r0]
    add r0, r5, #0x1600
    ldrh r0, [r0, #0x8c]
    cmp r0, #0x2
    bne .L_44
    ldr r0, _LIT3
    ldr r4, _LIT4
    add lr, r5, r0
    mov ip, #0x4
.L_80:
    ldmia r4!, {r0, r1, r2, r3}
    stmia lr!, {r0, r1, r2, r3}
    subs ip, ip, #0x1
    bne .L_80
    ldr r0, [r4]
    add r1, r5, #0xf00
    str r0, [lr]
    add r0, r5, #0x1000
    str r1, [r0, #0x648]
    bl func_0209e308
    ldr r1, _LIT0
    ldr r1, [r1]
    add r1, r1, #0x1600
    strh r0, [r1, #0x50]
    bl func_ov004_021f7de8
    cmp r0, #0x0
    movne r0, #0x1
    moveq r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293c2c
_LIT1: .word func_ov004_021f7c54
_LIT2: .word 0x0000168c
_LIT3: .word 0x00001648
_LIT4: .word data_ov004_02209894
