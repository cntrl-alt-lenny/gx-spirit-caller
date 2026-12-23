; func_ov004_021e2e1c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02208d00
        .extern data_ov004_02208d04
        .extern data_ov004_02293864
        .extern func_ov004_021e2ce8
        .extern func_ov004_021fe590
        .extern func_ov004_021ff71c
        .extern func_ov004_02200900
        .global func_ov004_021e2e1c
        .arm
func_ov004_021e2e1c:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, lr}
    sub sp, sp, #0x4
    mov r4, r0
    mov r0, #0xc
    mov r1, #0x4
    bl func_ov004_021ff71c
    ldr r2, _LIT0
    mov r1, #0x47
    str r0, [r2]
    strb r4, [r0, #0x8]
    mov r0, #0x0
    bl func_ov004_021fe590
    ldr r7, _LIT0
    ldr r8, _LIT1
    ldr r1, [r7]
    ldr r6, _LIT2
    str r0, [r1, #0x4]
    ldr r0, [r7]
    ldr lr, _LIT3
    ldr r3, [r0, #0x4]
    ldr r5, _LIT4
    ldrh r2, [r3, #0x4]
    mov r0, #0x1
    ldr r1, _LIT5
    bic r2, r2, #0xc00
    orr r2, r2, #0x400
    strh r2, [r3, #0x4]
    ldr r3, [r7]
    mov r2, #0x0
    ldr ip, [r3, #0x4]
    mov r3, #0x78
    ldr r9, [ip]
    bic r9, r9, #0xc00
    str r9, [ip]
    ldrb r4, [r8, r4]
    ldrh r8, [ip, #0x4]
    bic r8, r8, #0xf000
    orr r4, r8, r4, lsl #0xc
    strh r4, [ip, #0x4]
    ldr r4, [r7]
    ldrh r7, [r6]
    ldr ip, [r4, #0x4]
    ldrh r4, [r6, #0x2]
    and r7, r7, lr
    ldr r6, [ip]
    and r4, r4, #0xff
    and r5, r6, r5
    orr r4, r5, r4
    orr r4, r4, r7, lsl #0x10
    str r4, [ip]
    bl func_ov004_02200900
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1]
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, r8, r9, pc}
_LIT0: .word data_ov004_02293864
_LIT1: .word data_ov004_02208d00
_LIT2: .word data_ov004_02208d04
_LIT3: .word 0x000001ff
_LIT4: .word 0xfe00ff00
_LIT5: .word func_ov004_021e2ce8
