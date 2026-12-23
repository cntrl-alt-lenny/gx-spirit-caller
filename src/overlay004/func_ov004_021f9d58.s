; func_ov004_021f9d58 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c40
        .extern func_0209e788
        .extern func_0209efe8
        .extern func_0209f030
        .extern func_ov004_021f9c94
        .extern func_ov004_021ff92c
        .extern func_ov004_02200aa0
        .global func_ov004_021f9d58
        .arm
func_ov004_021f9d58:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r2, _LIT0
    mov r3, #0x1
    ldr r0, [r2]
    ldr r1, _LIT1
    add r0, r0, #0x1000
    strb r3, [r0, #0xb84]
    ldr r0, [r2]
    add r0, r0, r1
    bl func_0209e788
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x1300
    ldrh r0, [r0, #0xb8]
    cmp r0, #0x2
    beq .L_88
    ldr r0, _LIT2
    bl func_0209f030
    cmp r0, #0x2
    addne sp, sp, #0x4
    movne r0, #0x0
    ldmneia sp!, {pc}
.L_5c:
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldr r1, [r1]
    add r0, r1, r0
    bl func_0209e788
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x1300
    ldrh r0, [r0, #0xb8]
    cmp r0, #0x2
    bne .L_5c
.L_88:
    ldr r0, _LIT2
    bl func_0209efe8
    cmp r0, #0x2
    addne sp, sp, #0x4
    movne r0, #0x0
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x1000
    ldr r1, [r0, #0xb80]
    cmp r1, #0x0
    beq .L_c0
    mov r0, #0x0
    bl func_ov004_02200aa0
.L_c0:
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x1000
.L_cc:
    ldrb r1, [r0, #0xb84]
    cmp r1, #0x2
    bne .L_cc
    ldr r0, _LIT0
    bl func_ov004_021ff92c
    mov r0, #0x1
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c40
_LIT1: .word 0x000013b8
_LIT2: .word func_ov004_021f9c94
