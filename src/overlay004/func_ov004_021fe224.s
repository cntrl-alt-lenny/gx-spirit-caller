; func_ov004_021fe224 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .global func_ov004_021fe224
        .arm
func_ov004_021fe224:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x10
    cmp r1, #0x0
    ldr ip, [r0, #0x8]
    blt .L_40
    ldr r5, [ip, r1, lsl #0x3]
    ldr r4, _LIT0
    ldr r0, _LIT1
    and r4, r5, r4
    and r3, r3, #0xff
    and r2, r2, r0
    orr r0, r4, r3
    orr r0, r0, r2, lsl #0x10
    str r0, [ip, r1, lsl #0x3]
    add sp, sp, #0x10
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
.L_40:
    ldr r1, [ip]
    ldr lr, _LIT2
    ldr r4, _LIT1
    and r1, r1, lr
    mov r1, r1, lsr #0x10
    str r1, [sp]
    ldr r1, [ip]
    ldr r5, _LIT0
    and r1, r1, #0xff
    str r1, [sp, #0x4]
    ldr r6, [ip]
    and r1, r3, #0xff
    and r6, r6, r5
    and r7, r2, r4
    orr r1, r6, r1
    orr r1, r1, r7, lsl #0x10
    str r1, [ip]
    ldrb r1, [r0, #0xc]
    ldr r7, [sp]
    ldr r6, [sp, #0x4]
    cmp r1, #0x1
    sub r1, r3, r6
    addle sp, sp, #0x10
    sub r2, r2, r7
    mov r3, #0x1
    ldmleia sp!, {r4, r5, r6, r7, r8, pc}
.L_a8:
    ldr r6, [ip, r3, lsl #0x3]
    and r7, r6, lr
    mov r6, r7, lsr #0x10
    str r6, [sp, #0x8]
    ldr r6, [ip, r3, lsl #0x3]
    add r8, r2, r7, lsr #0x10
    and r6, r6, #0xff
    str r6, [sp, #0xc]
    ldr r7, [ip, r3, lsl #0x3]
    add r6, r6, r1
    and r7, r7, r5
    and r6, r6, #0xff
    and r8, r8, r4
    orr r6, r7, r6
    orr r6, r6, r8, lsl #0x10
    str r6, [ip, r3, lsl #0x3]
    ldrb r6, [r0, #0xc]
    add r3, r3, #0x1
    cmp r3, r6
    blt .L_a8
    add sp, sp, #0x10
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word 0xfe00ff00
_LIT1: .word 0x000001ff
_LIT2: .word 0x01ff0000
