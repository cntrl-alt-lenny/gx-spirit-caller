; func_ov004_021f1020 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02209390
        .extern data_ov004_02209398
        .extern data_ov004_022093a0
        .extern data_ov004_022093dc
        .extern data_ov004_02293974
        .extern func_ov004_021f090c
        .extern func_ov004_021fe5c8
        .global func_ov004_021f1020
        .arm
func_ov004_021f1020:
    stmdb sp!, {r4, r5, r6, lr}
    sub sp, sp, #0x10
    ldr r5, _LIT0
    ldr r4, _LIT1
    ldr r3, _LIT2
    ldrh ip, [r4]
    ldrh r4, [r3]
    ldr r3, _LIT3
    ldrh lr, [r5]
    ldr r3, [r3]
    mov r6, r0
    add r3, r3, #0x18
    sub r0, r6, #0x1
    mov r5, r1
    strh lr, [sp]
    strh ip, [sp, #0x2]
    strh ip, [sp, #0x4]
    strh r4, [sp, #0x6]
    strh r4, [sp, #0x8]
    cmp r0, #0x1
    add r4, r3, r2, lsl #0x2
    bhi .L_7c
    mov r0, r2
    bl func_ov004_021f090c
    cmp r0, #0x2
    ldreq r0, _LIT3
    ldreq r0, [r0]
    addeq r4, r0, #0x2c
    ldrne r0, _LIT3
    ldrne r0, [r0]
    addne r4, r0, #0x30
.L_7c:
    ldr r1, _LIT4
    mov r0, #0x3
    mla r0, r6, r0, r1
    ldrb r1, [r5, r0]
    cmp r1, #0x0
    beq .L_e8
    ldr r2, [r4]
    mov r0, #0x0
    bl func_ov004_021fe5c8
    ldr r5, [r4]
    add r0, sp, #0x0
    mov r1, r6, lsl #0x1
    ldrh r3, [r0, r1]
    ldr r0, _LIT5
    ldr r2, [r5]
    ldr r1, _LIT6
    and r3, r3, r0
    and r0, r2, r1
    orr r0, r0, r3, lsl #0x10
    str r0, [r5]
    ldr r1, [r4]
    add sp, sp, #0x10
    ldrh r0, [r1, #0x4]
    bic r0, r0, #0xc00
    orr r0, r0, #0xc00
    strh r0, [r1, #0x4]
    ldmia sp!, {r4, r5, r6, pc}
.L_e8:
    ldr r2, [r4]
    ldr r0, _LIT6
    ldr r1, [r2]
    and r0, r1, r0
    orr r0, r0, #0x1000000
    str r0, [r2]
    add sp, sp, #0x10
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_02209390
_LIT1: .word data_ov004_022093a0
_LIT2: .word data_ov004_02209398
_LIT3: .word data_ov004_02293974
_LIT4: .word data_ov004_022093dc
_LIT5: .word 0x000001ff
_LIT6: .word 0xfe00ff00
