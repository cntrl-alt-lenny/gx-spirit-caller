; func_ov004_021e642c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022092d0
        .extern data_ov004_022092dc
        .extern data_ov004_02293b20
        .extern func_ov004_021fe330
        .global func_ov004_021e642c
        .arm
func_ov004_021e642c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    cmp r0, #0x0
    addlt sp, sp, #0x4
    ldmltia sp!, {pc}
    cmp r0, #0xa
    bge .L_58
    ldr r2, _LIT0
    ldr r3, _LIT1
    ldr r2, [r2]
    add sp, sp, #0x4
    add r0, r2, r0, lsl #0x2
    ldr ip, [r0, #0x10]
    ldr r0, [ip]
    bic r0, r0, #0xc00
    str r0, [ip]
    ldrh r2, [ip, #0x4]
    ldrb r0, [r3, r1]
    bic r1, r2, #0xf000
    orr r0, r1, r0, lsl #0xc
    strh r0, [ip, #0x4]
    ldmia sp!, {pc}
.L_58:
    sub r3, r0, #0xa
    cmp r3, #0x2
    bge .L_a0
    ldr r0, _LIT0
    ldr r2, _LIT1
    ldr r0, [r0]
    add sp, sp, #0x4
    add r0, r0, r3, lsl #0x2
    ldr ip, [r0, #0x38]
    ldr r0, [ip]
    bic r0, r0, #0xc00
    str r0, [ip]
    ldrh r3, [ip, #0x4]
    ldrb r0, [r2, r1]
    bic r1, r3, #0xf000
    orr r0, r1, r0, lsl #0xc
    strh r0, [ip, #0x4]
    ldmia sp!, {pc}
.L_a0:
    ldr r2, _LIT0
    ldr r3, _LIT2
    ldr r2, [r2]
    sub r0, r0, #0xc
    add r0, r2, r0, lsl #0x2
    ldrb r3, [r3, r1]
    ldr r0, [r0, #0x40]
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021fe330
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b20
_LIT1: .word data_ov004_022092dc
_LIT2: .word data_ov004_022092d0
