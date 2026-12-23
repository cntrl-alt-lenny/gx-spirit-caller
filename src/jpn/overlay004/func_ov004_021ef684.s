; func_ov004_021ef684 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02209314
        .extern data_ov004_02209330
        .extern data_ov004_0220aad0
        .extern data_ov004_0229395c
        .extern func_02094500
        .extern func_020a734c
        .extern func_ov004_021e3620
        .extern func_ov004_021e38ac
        .extern func_ov004_021e3c54
        .extern func_ov004_021e76cc
        .extern func_ov004_021e7744
        .extern func_ov004_021eed94
        .extern func_ov004_021eedf4
        .extern func_ov004_021ef550
        .extern func_ov004_021ef5ac
        .extern func_ov004_021fe590
        .extern func_ov004_021fef2c
        .extern func_ov004_021ff71c
        .global func_ov004_021ef684
        .arm
func_ov004_021ef684:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0x24
    ldr r7, _LIT0
    ldr ip, _LIT1
    ldmia r7!, {r0, r1, r2, r3}
    add r6, sp, #0xc
    stmia r6!, {r0, r1, r2, r3}
    ldrb r5, [ip]
    ldrb r4, [ip, #0x1]
    ldrb lr, [ip, #0x2]
    ldrb r3, [ip, #0x3]
    ldrb r2, [ip, #0x4]
    ldr ip, [r7]
    mov r0, #0x18
    mov r1, #0x4
    str ip, [r6]
    strb r5, [sp]
    strb r4, [sp, #0x1]
    strb lr, [sp, #0x2]
    strb r3, [sp, #0x3]
    strb r2, [sp, #0x4]
    bl func_ov004_021ff71c
    ldr r2, _LIT2
    mov r1, #0x0
    str r0, [r2]
    add r0, sp, #0x8
    bl func_ov004_021e76cc
    ldr r0, _LIT2
    ldr r2, [sp, #0x8]
    add r1, sp, #0xc
    ldr r0, [r0]
    ldr r1, [r1, r2, lsl #0x2]
    add r0, r0, #0x8
    blx r1
    ldr r0, _LIT2
    ldr r1, _LIT3
    ldr r4, [r0]
    mov r2, #0x3
    add r0, r4, #0x8
    bl func_020a734c
    cmp r0, #0x0
    movne r0, #0x3
    strneb r0, [r4, #0x14]
    bne .L_d0
    add r0, r4, #0x8
    mov r1, #0x0
    mov r2, #0xc
    bl func_02094500
    ldr r0, _LIT2
    mov r1, #0x0
    ldr r0, [r0]
    strb r1, [r0, #0x14]
.L_d0:
    bl func_ov004_021ef5ac
    ldr r0, [sp, #0x8]
    add r0, r0, #0xb
    bl func_ov004_021e3c54
    ldr r2, [sp, #0x8]
    add r0, sp, #0x0
    ldrb r0, [r0, r2]
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3620
    mov r0, #0x2
    bl func_ov004_021e38ac
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021fef2c
    ldr r2, _LIT2
    mov r1, #0x3f
    ldr r2, [r2]
    str r0, [r2]
    mov r0, #0x0
    bl func_ov004_021fe590
    ldr r1, _LIT2
    ldr r2, [r1]
    str r0, [r2, #0x4]
    ldr r0, [r1]
    ldr r1, [r0, #0x4]
    ldrh r0, [r1, #0x4]
    bic r0, r0, #0xc00
    orr r0, r0, #0xc00
    strh r0, [r1, #0x4]
    bl func_ov004_021eed94
    bl func_ov004_021eedf4
    ldr r0, _LIT4
    bl func_ov004_021e7744
    add sp, sp, #0x24
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_02209330
_LIT1: .word data_ov004_02209314
_LIT2: .word data_ov004_0229395c
_LIT3: .word data_ov004_0220aad0
_LIT4: .word func_ov004_021ef550
