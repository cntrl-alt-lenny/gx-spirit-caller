; func_ov004_021fe3b8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .global func_ov004_021fe3b8
        .arm
func_ov004_021fe3b8:
    stmdb sp!, {r4, lr}
    cmp r1, #0x0
    ldr ip, [r0, #0x8]
    blt .L_54
    cmp r2, #0x100
    beq .L_38
    cmp r2, #0x300
    beq .L_38
    ldr r3, [ip, r1, lsl #0x3]
    ldr r0, _LIT0
    and r0, r3, r0
    orr r0, r0, r2
    str r0, [ip, r1, lsl #0x3]
    ldmia sp!, {r4, pc}
.L_38:
    ldr lr, [ip, r1, lsl #0x3]
    ldr r0, _LIT0
    and r0, lr, r0
    orr r0, r0, r2
    orr r0, r0, r3, lsl #0x19
    str r0, [ip, r1, lsl #0x3]
    ldmia sp!, {r4, pc}
.L_54:
    ldrb lr, [r0, #0xc]
    mov r1, #0x0
    cmp lr, #0x0
    ldmleia sp!, {r4, pc}
    mov r4, r3, lsl #0x19
    ldr r3, _LIT0
.L_6c:
    cmp r2, #0x100
    beq .L_8c
    cmp r2, #0x300
    ldrne lr, [ip, r1, lsl #0x3]
    andne lr, lr, r3
    orrne lr, lr, r2
    strne lr, [ip, r1, lsl #0x3]
    bne .L_a0
.L_8c:
    ldr lr, [ip, r1, lsl #0x3]
    and lr, lr, r3
    orr lr, lr, r2
    orr lr, r4, lr
    str lr, [ip, r1, lsl #0x3]
.L_a0:
    ldrb lr, [r0, #0xc]
    add r1, r1, #0x1
    cmp r1, lr
    blt .L_6c
    ldmia sp!, {r4, pc}
_LIT0: .word 0xc1fffcff
