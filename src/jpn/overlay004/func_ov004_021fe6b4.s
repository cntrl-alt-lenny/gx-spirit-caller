; func_ov004_021fe6b4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_0208bca0
        .extern func_020904f4
        .extern func_0209053c
        .global func_ov004_021fe6b4
        .arm
func_ov004_021fe6b4:
    stmdb sp!, {r4, r5, r6, lr}
    mov r6, r0
    mov r0, #0x1
    mov r5, #0x0
    bl func_020904f4
    ldrb r2, [r6, #0x3]
    ldrb r1, [r6, #0x2]
    mov r4, r0
    cmp r1, r2
    beq .L_48
    ldrh r1, [r6]
    add r0, r2, r1
    sub r0, r0, #0x1
    bl func_0208bca0
    strb r0, [r6, #0x3]
    ldrb r0, [r6, #0x3]
    add r0, r6, r0, lsl #0x2
    ldr r5, [r0, #0x4]
.L_48:
    mov r0, r4
    bl func_0209053c
    mov r0, r5
    ldmia sp!, {r4, r5, r6, pc}
