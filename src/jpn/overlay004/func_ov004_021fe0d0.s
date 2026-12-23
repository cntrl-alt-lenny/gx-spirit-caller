; func_ov004_021fe0d0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .global func_ov004_021fe0d0
        .arm
func_ov004_021fe0d0:
    stmdb sp!, {r4, lr}
    cmp r1, #0x0
    ldr ip, [r0, #0x8]
    blt .L_38
    ldr r0, [ip, r1, lsl #0x3]
    add lr, ip, r1, lsl #0x3
    bic r0, r0, #0xc00
    orr r0, r0, r2, lsl #0xa
    str r0, [ip, r1, lsl #0x3]
    ldrh r0, [lr, #0x4]
    bic r0, r0, #0xf000
    orr r0, r0, r3, lsl #0xc
    strh r0, [lr, #0x4]
    ldmia sp!, {r4, pc}
.L_38:
    ldrb lr, [r0, #0xc]
    mov r1, #0x0
    cmp lr, #0x0
    ldmleia sp!, {r4, pc}
    mov r4, r2, lsl #0xa
    mov lr, r3, lsl #0xc
.L_50:
    ldr r2, [ip, r1, lsl #0x3]
    add r3, ip, r1, lsl #0x3
    bic r2, r2, #0xc00
    orr r2, r2, r4
    str r2, [ip, r1, lsl #0x3]
    ldrh r2, [r3, #0x4]
    add r1, r1, #0x1
    bic r2, r2, #0xf000
    orr r2, r2, lr
    strh r2, [r3, #0x4]
    ldrb r2, [r0, #0xc]
    cmp r1, r2
    blt .L_50
    ldmia sp!, {r4, pc}
