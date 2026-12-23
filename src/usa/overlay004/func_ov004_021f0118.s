; func_ov004_021f0118 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293974
        .extern func_ov004_021f14c8
        .global func_ov004_021f0118
        .arm
func_ov004_021f0118:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r5, _LIT0
    mov r4, #0x0
.L_10:
    ldr r0, [r5]
    add r1, r0, r4
    ldrb r0, [r1, #0x4]
    cmp r0, #0x0
    beq .L_44
    sub r0, r0, #0x1
    strb r0, [r1, #0x4]
    ldr r0, [r5]
    add r0, r0, r4
    ldrb r0, [r0, #0x4]
    cmp r0, #0x0
    bne .L_44
    bl func_ov004_021f14c8
.L_44:
    add r4, r4, #0x1
    cmp r4, #0x4
    blt .L_10
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293974
