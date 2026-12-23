; func_ov004_021e2ce8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02208d00
        .extern data_ov004_02208d04
        .extern data_ov004_02293864
        .extern func_0208bca0
        .extern func_0208bcf8
        .extern func_ov004_021fe5c8
        .global func_ov004_021e2ce8
        .arm
func_ov004_021e2ce8:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x28
    ldr r0, [r0]
    ldrb r0, [r0, #0x9]
    add r0, r0, #0x1
    bl func_0208bca0
    ldr r2, _LIT0
    mov r1, #0x5
    ldr r3, [r2]
    strb r0, [r3, #0x9]
    ldr r0, [r2]
    ldrb r0, [r0, #0x9]
    bl func_0208bcf8
    ldr r2, _LIT0
    add r1, r0, #0x47
    ldr r2, [r2]
    mov r0, #0x0
    ldr r2, [r2, #0x4]
    bl func_ov004_021fe5c8
    ldr r3, _LIT0
    ldr lr, _LIT1
    ldr r0, [r3]
    ldr r2, _LIT2
    ldr r5, [r0, #0x4]
    ldr r1, _LIT3
    ldrh r4, [r5, #0x4]
    ldr r0, _LIT4
    bic r4, r4, #0xc00
    orr r4, r4, #0x400
    strh r4, [r5, #0x4]
    ldr r4, [r3]
    ldrb r5, [r4, #0x8]
    ldr ip, [r4, #0x4]
    ldr r4, [ip]
    ldrb lr, [lr, r5]
    bic r4, r4, #0xc00
    str r4, [ip]
    ldrh r4, [ip, #0x4]
    bic r4, r4, #0xf000
    orr r4, r4, lr, lsl #0xc
    strh r4, [ip, #0x4]
    ldr r4, [r3]
    ldrh r3, [r2, #0x2]
    ldr r4, [r4, #0x4]
    ldrh lr, [r2]
    ldr ip, [r4]
    and r2, r3, #0xff
    and r1, ip, r1
    and r3, lr, r0
    orr r0, r1, r2
    orr r0, r0, r3, lsl #0x10
    str r0, [r4]
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293864
_LIT1: .word data_ov004_02208d00
_LIT2: .word data_ov004_02208d04
_LIT3: .word 0xfe00ff00
_LIT4: .word 0x000001ff
