; func_ov004_021fdf50 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .global func_ov004_021fdf50
        .arm
func_ov004_021fdf50:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    cmp r1, #0x0
    ldr lr, [r0, #0x8]
    blt .L_30
    add r1, lr, r1, lsl #0x3
    ldrh r0, [r1, #0x4]
    add sp, sp, #0x4
    bic r0, r0, #0xc00
    orr r0, r0, r2, lsl #0xa
    strh r0, [r1, #0x4]
    ldmia sp!, {pc}
.L_30:
    ldrb r1, [r0, #0xc]
    mov ip, #0x0
    cmp r1, #0x0
    addle sp, sp, #0x4
    ldmleia sp!, {pc}
    mov r3, r2, lsl #0xa
.L_48:
    add r2, lr, ip, lsl #0x3
    ldrh r1, [r2, #0x4]
    add ip, ip, #0x1
    bic r1, r1, #0xc00
    orr r1, r1, r3
    strh r1, [r2, #0x4]
    ldrb r1, [r0, #0xc]
    cmp ip, r1
    blt .L_48
    add sp, sp, #0x4
    ldmia sp!, {pc}
