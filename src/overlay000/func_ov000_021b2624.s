; func_ov000_021b2624 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c7c8c
        .extern func_020139b4
        .extern func_02018b94
        .extern func_0201b7e0
        .extern func_ov000_021af4d8
        .extern func_ov000_021b256c
        .extern func_ov011_021cacec
        .extern func_ov012_021ca3fc
        .global func_ov000_021b2624
        .arm
func_ov000_021b2624:
    stmdb sp!, {r3, r4, r5, r6, r7, lr}
    mov r7, r0
    ldr r5, [r7, #0x8]
    mvn r0, #0x0
    cmp r5, r0
    ldr r6, [r7]
    ldr r4, _LIT0
    bne .L_28
    bl func_020139b4
    mov r5, r0
.L_28:
    ldr r1, [r7]
    mvn r0, #0x0
    cmp r1, r0
    moveq r6, #0x1
    bl func_02018b94
    bl func_0201b7e0
    cmp r0, #0x3
    ldr r1, [r7, #0x4]
    bne .L_5c
    mov r0, r6
    mov r2, r5
    bl func_ov000_021b256c
    b .L_a8
.L_5c:
    mvn r0, #0x0
    cmp r1, r0
    bne .L_9c
    add r0, r4, #0x1000
    ldr r0, [r0, #0xf84]
    mov r0, r0, lsl #0x1c
    movs r0, r0, lsr #0x1c
    beq .L_90
    cmp r0, #0x1
    bne .L_a8
    mov r0, #0x1
    bl func_ov012_021ca3fc
    b .L_a8
.L_90:
    mov r0, #0x1
    bl func_ov011_021cacec
    b .L_a8
.L_9c:
    mov r0, r6
    mov r2, r5
    bl func_ov000_021af4d8
.L_a8:
    mov r0, #0x1
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
_LIT0: .word data_ov000_021c7c8c
