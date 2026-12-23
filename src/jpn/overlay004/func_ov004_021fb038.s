; func_ov004_021fb038 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939e8
        .extern func_020a1c50
        .global func_ov004_021fb038
        .arm
func_ov004_021fb038:
    stmdb sp!, {r4, r5, r6, lr}
    ldr r4, _LIT0
    ldr r0, [r4]
    ldrh r0, [r0, #0x2]
    cmp r0, #0x0
    moveq r0, #0x0
    ldmeqia sp!, {r4, r5, r6, pc}
    mov r6, #0x1
    mov r5, r6
.L_24:
    ldr r1, [r4]
    mov r0, r5, lsl r6
    ldrh r1, [r1, #0x2]
    ands r0, r1, r0
    beq .L_4c
    mov r0, r6
    bl func_020a1c50
    cmp r0, #0x0
    moveq r0, #0x0
    ldmeqia sp!, {r4, r5, r6, pc}
.L_4c:
    add r0, r6, #0x1
    mov r0, r0, lsl #0x10
    mov r6, r0, lsr #0x10
    cmp r6, #0x10
    bcc .L_24
    mov r0, #0x1
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_022939e8
