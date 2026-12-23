; func_ov004_021fee54 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022097e4
        .extern data_ov004_022097e8
        .extern data_ov004_02293a24
        .extern func_0208f838
        .extern func_0208f8a0
        .extern func_0209281c
        .global func_ov004_021fee54
        .arm
func_ov004_021fee54:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r4, r1
    ldrb r0, [r4]
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldr r2, [r1]
    add r0, r2, r0
    cmp r4, r0
    bne .L_78
    ldr r1, _LIT2
    ldr r0, [r2, #0x748]
    ldrh r2, [r1]
    ldrh r1, [r1, #0x2]
    mul r1, r2, r1
    mov r5, r1, lsl #0x5
    mov r1, r5
    bl func_0209281c
    ldr r1, _LIT0
    ldr r0, _LIT3
    ldr r2, [r1]
    ldrh r1, [r0]
    ldr r0, [r2, #0x748]
    mov r2, r5
    mov r1, r1, lsl #0x5
    bl func_0208f8a0
    b .L_b8
.L_78:
    ldr r1, _LIT2
    ldr r0, [r2, #0x780]
    ldrh r2, [r1, #0x4]
    ldrh r1, [r1, #0x6]
    mul r1, r2, r1
    mov r5, r1, lsl #0x5
    mov r1, r5
    bl func_0209281c
    ldr r1, _LIT0
    ldr r0, _LIT3
    ldr r2, [r1]
    ldrh r1, [r0, #0x2]
    ldr r0, [r2, #0x780]
    mov r2, r5
    mov r1, r1, lsl #0x5
    bl func_0208f838
.L_b8:
    mov r0, #0x0
    strb r0, [r4]
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293a24
_LIT1: .word 0x00000794
_LIT2: .word data_ov004_022097e8
_LIT3: .word data_ov004_022097e4
