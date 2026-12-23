; func_ov004_021f02b8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022095e4
        .extern data_ov004_02293bc4
        .extern data_ov004_02293bd4
        .global func_ov004_021f02b8
        .arm
func_ov004_021f02b8:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldrb ip, [r1]
    ldrb r3, [r1, #0x1]
    ldrb r2, [r1, #0x2]
    ldrb r1, [r1, #0x3]
    strb ip, [sp]
    ldrb lr, [r0]
    add r4, sp, #0x0
    strb r3, [sp, #0x1]
    strb r2, [sp, #0x2]
    strb r1, [sp, #0x3]
    mov ip, #0x0
.L_3c:
    ldrb r0, [r4]
    cmp lr, r0
    bne .L_9c
    ldr r0, _LIT2
    mov r3, #0x14
    ldr r2, [r0]
    ands r1, ip, #0x1
    add r1, r2, ip
    strb r3, [r1, #0x4]
    beq .L_80
    ldr r1, [r0]
    sub r0, ip, #0x1
    add r0, r1, r0
    mov r1, #0x0
    strb r1, [r0, #0x4]
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_80:
    ldr r1, [r0]
    add r0, ip, #0x1
    add r0, r1, r0
    mov r1, #0x0
    strb r1, [r0, #0x4]
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_9c:
    add ip, ip, #0x1
    cmp ip, #0x4
    add r4, r4, #0x1
    blt .L_3c
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022095e4
_LIT1: .word data_ov004_02293bc4
_LIT2: .word data_ov004_02293bd4
