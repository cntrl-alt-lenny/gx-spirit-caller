; func_ov004_021dfbb4 - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021df280
        .extern func_ov004_021df2fc
        .global func_ov004_021dfbb4
        .thumb
func_ov004_021dfbb4:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x4
    add r5, r0, #0x0
    add r7, r1, #0x0
    add r6, r2, #0x0
    ldr r3, [r5, #0x10]
    lsr r0, r3, #0x3
    mov r1, #0x3f
    and r0, r1
    lsl r2, r6, #0x3
    add r1, r3, r2
    str r1, [r5, #0x10]
    ldr r1, [r5, #0x10]
    cmp r1, r2
    bcs .L_24
    ldr r1, [r5, #0x14]
    add r1, r1, #0x1
    str r1, [r5, #0x14]
.L_24:
    ldr r2, [r5, #0x14]
    lsr r1, r6, #0x1d
    add r1, r2, r1
    str r1, [r5, #0x14]
    mov r1, #0x40
    sub r4, r1, r0
    cmp r6, r4
    bcc .L_6a
    add r1, r5, #0x0
    add r1, #0x18
    add r0, r1, r0
    add r1, r7, #0x0
    add r2, r4, #0x0
    bl func_ov004_021df280
    add r0, r5, #0x0
    add r1, r5, #0x0
    add r1, #0x18
    bl func_ov004_021df2fc
    add r0, r4, #0x0
    add r0, #0x3f
    cmp r0, r6
    bcs .L_66
.L_54:
    add r0, r5, #0x0
    add r1, r7, r4
    bl func_ov004_021df2fc
    add r4, #0x40
    add r0, r4, #0x0
    add r0, #0x3f
    cmp r0, r6
    bcc .L_54
.L_66:
    mov r0, #0x0
    b .L_6c
.L_6a:
    mov r4, #0x0
.L_6c:
    add r5, #0x18
    add r0, r5, r0
    add r1, r7, r4
    sub r2, r6, r4
    bl func_ov004_021df280
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
