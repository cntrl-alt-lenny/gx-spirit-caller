; func_ov004_021fe914 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_0208bd88
        .extern func_020905dc
        .extern func_02090624
        .global func_ov004_021fe914
        .arm
func_ov004_021fe914:
    stmdb sp!, {r4, r5, r6, lr}
    mov r6, r0
    mov r0, #0x1
    mov r5, #0x0
    bl func_020905dc
    ldrb r2, [r6, #0x3]
    ldrb r1, [r6, #0x2]
    mov r4, r0
    cmp r1, r2
    beq .L_48
    ldrh r1, [r6]
    add r0, r2, r1
    sub r0, r0, #0x1
    bl func_0208bd88
    strb r0, [r6, #0x3]
    ldrb r0, [r6, #0x3]
    add r0, r6, r0, lsl #0x2
    ldr r5, [r0, #0x4]
.L_48:
    mov r0, r4
    bl func_02090624
    mov r0, r5
    ldmia sp!, {r4, r5, r6, pc}
