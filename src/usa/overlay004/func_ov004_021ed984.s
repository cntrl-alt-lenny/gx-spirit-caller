; func_ov004_021ed984 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02209254
        .extern data_ov004_02209258
        .extern data_ov004_02293954
        .extern func_ov004_021fe590
        .extern func_ov004_021fe5c8
        .global func_ov004_021ed984
        .arm
func_ov004_021ed984:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, lr}
    ldr r0, _LIT0
    mov r9, #0x0
    ldr r0, [r0]
    ldrb r4, [r0, #0x51]
    cmp r4, #0x5
    movgt r4, #0x5
    cmp r4, #0x0
    ble .L_7c
    ldr r1, _LIT1
    ldr r0, _LIT2
    ldrb r8, [r1]
    ldrb r7, [r0]
    ldr sl, _LIT0
    mov r6, r9
    mov r5, r9
.L_40:
    mov r0, r6
    mov r1, r8
    bl func_ov004_021fe590
    ldr r2, [sl]
    mov r1, r7
    add r2, r2, r9, lsl #0x2
    str r0, [r2, #0x10]
    mov r0, r5
    bl func_ov004_021fe590
    ldr r1, [sl]
    add r1, r1, r9, lsl #0x2
    add r9, r9, #0x1
    str r0, [r1, #0x24]
    cmp r9, r4
    blt .L_40
.L_7c:
    ldr r7, _LIT1
    mov r6, #0x0
    ldr r9, _LIT0
    mov r5, r6
    ldr r8, _LIT3
.L_90:
    ldr r0, [r9]
    ldrb r1, [r7]
    ldr r2, [r0, #0x10]
    mov r0, r5
    bl func_ov004_021fe5c8
    ldr r0, [r9]
    add r7, r7, #0x1
    ldr r1, [r0, #0x10]
    add r0, r0, r6, lsl #0x1
    ldrh r1, [r1, #0x4]
    add r6, r6, #0x1
    cmp r6, #0x3
    and r1, r1, r8
    strh r1, [r0, #0x42]
    bcc .L_90
    ldr r7, _LIT2
    mov r6, #0x0
    ldr r9, _LIT0
    mov r5, r6
    ldr r8, _LIT3
.L_e0:
    ldr r0, [r9]
    ldrb r1, [r7]
    ldr r2, [r0, #0x24]
    mov r0, r5
    bl func_ov004_021fe5c8
    ldr r0, [r9]
    add r7, r7, #0x1
    ldr r1, [r0, #0x24]
    add r0, r0, r6, lsl #0x1
    ldrh r1, [r1, #0x4]
    add r6, r6, #0x1
    cmp r6, #0x4
    and r1, r1, r8
    strh r1, [r0, #0x48]
    bcc .L_e0
    cmp r4, #0x0
    mov r0, #0x0
    ldmleia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
    ldr r1, _LIT0
.L_12c:
    ldr r2, [r1]
    add r2, r2, r0, lsl #0x2
    ldr r3, [r2, #0x10]
    ldrh r2, [r3, #0x4]
    bic r2, r2, #0xc00
    orr r2, r2, #0xc00
    strh r2, [r3, #0x4]
    ldr r2, [r1]
    add r2, r2, r0, lsl #0x2
    ldr r3, [r2, #0x24]
    add r0, r0, #0x1
    ldrh r2, [r3, #0x4]
    cmp r0, r4
    bic r2, r2, #0xc00
    orr r2, r2, #0xc00
    strh r2, [r3, #0x4]
    blt .L_12c
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
_LIT0: .word data_ov004_02293954
_LIT1: .word data_ov004_02209254
_LIT2: .word data_ov004_02209258
_LIT3: .word 0x000003ff
