; func_ov000_021b1c4c - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern GetSystemWork
        .extern data_ov000_021b5798
        .extern func_020139b4
        .extern func_02018b34
        .extern func_02018b94
        .global func_ov000_021b1c4c
        .arm
func_ov000_021b1c4c:
    stmdb sp!, {r3, r4, r5, lr}
    mov r5, r0
    bl func_02018b94
    ldr r2, [r0, #0x14]
    ldr r1, [r5]
    bic r2, r2, #0xff
    and r1, r1, #0xff
    orr r1, r2, r1
    str r1, [r0, #0x14]
    bl func_02018b94
    ldr r2, [r0, #0x1c]
    ldr r1, [r5, #0x4]
    bic r2, r2, #0x1f0000
    mov r1, r1, lsl #0x1b
    orr r1, r2, r1, lsr #0xb
    str r1, [r0, #0x1c]
    ldr r4, [r5, #0xc]
    mvn r0, #0x0
    cmp r4, r0
    bne .L_58
    bl func_020139b4
    mov r4, r0
.L_58:
    bl func_02018b94
    ldr r2, [r5, #0x8]
    ldr r1, _LIT0
    sub r2, r2, #0x1
    add r2, r2, r2, lsl #0x1
    add r1, r1, r2
    ldrb r1, [r4, r1]
    ldr r2, [r0, #0x1c]
    bic r2, r2, #0xff00
    mov r1, r1, lsl #0x18
    orr r1, r2, r1, lsr #0x10
    str r1, [r0, #0x1c]
    mov r0, #0x1
    bl func_02018b34
    bl GetSystemWork
    ldr r1, [r0, #0x8e0]
    bic r1, r1, #0x1
    orr r1, r1, #0x1
    str r1, [r0, #0x8e0]
    mov r0, #0x1
    ldmia sp!, {r3, r4, r5, pc}
_LIT0: .word data_ov000_021b5798
