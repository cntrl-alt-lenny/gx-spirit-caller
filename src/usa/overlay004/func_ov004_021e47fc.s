; func_ov004_021e47fc - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02208da4
        .extern data_ov004_02208da8
        .extern data_ov004_022938bc
        .extern func_ov004_021fe0d0
        .global func_ov004_021e47fc
        .arm
func_ov004_021e47fc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    cmp r0, #0x0
    addlt sp, sp, #0x4
    ldmltia sp!, {pc}
    cmp r0, #0x2f
    bge .L_58
    ldr r2, _LIT0
    ldr r3, _LIT1
    ldr r2, [r2]
    add sp, sp, #0x4
    add r0, r2, r0, lsl #0x2
    ldr ip, [r0, #0x30]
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
    sub r3, r0, #0x2f
    cmp r3, #0x4
    bge .L_a0
    ldr r0, _LIT0
    ldr r2, _LIT1
    ldr r0, [r0]
    add sp, sp, #0x4
    add r0, r0, r3, lsl #0x2
    ldr ip, [r0, #0xec]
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
    sub r0, r0, #0x33
    add r0, r2, r0, lsl #0x2
    ldrb r3, [r3, r1]
    ldr r0, [r0, #0xfc]
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021fe0d0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022938bc
_LIT1: .word data_ov004_02208da4
_LIT2: .word data_ov004_02208da8
