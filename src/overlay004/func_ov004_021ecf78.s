; func_ov004_021ecf78 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bb4
        .extern func_020945f4
        .extern func_ov004_021feec4
        .extern func_ov004_02200740
        .global func_ov004_021ecf78
        .arm
func_ov004_021ecf78:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0x34
    mov r7, r0
    mov r0, #0x2a
    ldr r2, _LIT0
    mul r4, r7, r0
    ldr r0, [r2]
    mov r6, r1
    ldr r0, [r0]
    mov r1, #0x20
    add r0, r0, r4
    bl func_ov004_02200740
    ldr r2, _LIT0
    mov r1, #0x1c
    mul r5, r6, r1
    ldr r2, [r2]
    mov r6, r0
    ldrb r1, [r2, #0x51]
    cmp r7, r1
    addge sp, sp, #0x34
    ldmgeia sp!, {r4, r5, r6, r7, pc}
    add r0, sp, #0xc
    cmp r6, #0x10
    mov r1, #0x0
    mov r2, #0x22
    addle r5, r5, #0x6
    bl func_020945f4
    cmp r6, #0x10
    movle ip, r6
    movgt ip, #0x10
    cmp ip, #0x0
    mov r7, #0x0
    ble .L_b0
    ldr r0, _LIT0
    ldr r3, [r0]
    add r0, sp, #0xc
.L_90:
    ldr r2, [r3]
    mov r1, r7, lsl #0x1
    add r2, r4, r2
    ldrb r2, [r7, r2]
    add r7, r7, #0x1
    cmp r7, ip
    strh r2, [r0, r1]
    blt .L_90
.L_b0:
    mov r1, #0xa
    add r0, sp, #0xc
    str r1, [sp]
    str r0, [sp, #0x4]
    mov r2, #0x1
    str r2, [sp, #0x8]
    ldr r0, _LIT0
    mov r2, r5
    ldr r0, [r0]
    mov r3, #0x2
    ldr r0, [r0, #0xc]
    bl func_ov004_021feec4
    cmp r6, #0x10
    addle sp, sp, #0x34
    ldmleia sp!, {r4, r5, r6, r7, pc}
    add r0, sp, #0xc
    mov r1, #0x0
    mov r2, #0x22
    bl func_020945f4
    sub r6, r6, #0x10
    cmp r6, #0x0
    mov r3, #0x0
    ble .L_13c
    ldr r0, _LIT0
    ldr r7, [r0]
    add r0, sp, #0xc
.L_118:
    ldr r1, [r7]
    add r2, r3, #0x10
    add r1, r4, r1
    ldrb r2, [r2, r1]
    mov r1, r3, lsl #0x1
    add r3, r3, #0x1
    strh r2, [r0, r1]
    cmp r3, r6
    blt .L_118
.L_13c:
    mov r1, #0xa
    add r0, sp, #0xc
    str r1, [sp]
    str r0, [sp, #0x4]
    mov r2, #0x1
    str r2, [sp, #0x8]
    ldr r0, _LIT0
    add r2, r5, #0xc
    ldr r0, [r0]
    mov r3, #0x2
    ldr r0, [r0, #0xc]
    bl func_ov004_021feec4
    add sp, sp, #0x34
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_02293bb4
