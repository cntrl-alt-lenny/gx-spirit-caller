; func_ov004_021e17fc - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern func_020a7274
        .extern func_ov004_021e09a0
        .extern func_ov004_021e1b20
        .global func_ov004_021e17fc
        .thumb
func_ov004_021e17fc:
    push {r4, r5, r6, lr}
    sub sp, #0x10
    add r5, r1, #0x0
    add r6, r2, #0x0
    add r4, r3, #0x0
    add r1, sp, #0x4
    add r2, sp, #0x8
    bl func_ov004_021e1b20
    add r1, r0, #0x0
    cmp r1, #0x0
    bne .L_22
    mov r0, #0x0
    add sp, #0x10
    pop {r4, r5, r6}
    pop {r3}
    bx r3
.L_22:
    ldr r0, [sp, #0x4]
    cmp r0, r5
    beq .L_32
    mov r0, #0x0
    add sp, #0x10
    pop {r4, r5, r6}
    pop {r3}
    bx r3
.L_32:
    cmp r4, #0x0
    beq .L_4c
    mov r0, #0x10
    str r0, [sp]
    add r0, r6, #0x0
    ldr r2, [sp, #0x8]
    add r3, r4, #0x0
    bl func_ov004_021e09a0
    ldr r0, [sp, #0x8]
    sub r0, #0x8
    str r0, [sp, #0x8]
    b .L_54
.L_4c:
    add r0, r6, #0x0
    ldr r2, [sp, #0x8]
    bl func_020a7274
.L_54:
    ldr r0, [sp, #0x8]
    add sp, #0x10
    pop {r4, r5, r6}
    pop {r3}
    bx r3
