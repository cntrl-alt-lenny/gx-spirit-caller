; func_ov004_021e1390 - byte-exact Thumb disassembly of USA overlay 4.

        .text
        .extern func_020b377c
        .global func_ov004_021e1390
        .thumb
func_ov004_021e1390:
    push {r4, r5, r6, r7, lr}
    sub sp, #0xc
    add r6, r0, #0x0
    add r7, r1, #0x0
    str r2, [sp]
    mov r4, #0x0
    add r5, r4, #0x0
    lsl r0, r2, #0x0
    cmp r0, #0x0
    ble .L_c6
    str r4, [sp, #0x4]
.L_16:
    ldrsb r0, [r7, r5]
    cmp r0, #0x63
    bgt .L_72
    cmp r0, #0x63
    bge .L_8c
    cmp r0, #0x61
    bgt .L_6c
    cmp r0, #0x61
    bge .L_8c
    add r1, r0, #0x0
    sub r1, #0x30
    cmp r1, #0x16
    bhi .L_98
    add r1, r1, r1
    add r1, pc
    ldrh r1, [r1, #0x8]
    lsl r1, r1, #0x10
    asr r1, r1, #0x10
    add r1, pc
    bx r1
.L_3e:
    .short .L_86 - .L_3e + 1
    .short .L_86 - .L_3e + 1
    .short .L_86 - .L_3e + 1
    .short .L_86 - .L_3e + 1
    .short .L_86 - .L_3e + 1
    .short .L_86 - .L_3e + 1
    .short .L_86 - .L_3e + 1
    .short .L_86 - .L_3e + 1
    .short .L_86 - .L_3e + 1
    .short .L_86 - .L_3e + 1
    .short .L_98 - .L_3e + 1
    .short .L_98 - .L_3e + 1
    .short .L_98 - .L_3e + 1
    .short .L_98 - .L_3e + 1
    .short .L_98 - .L_3e + 1
    .short .L_98 - .L_3e + 1
    .short .L_98 - .L_3e + 1
    .short .L_92 - .L_3e + 1
    .short .L_92 - .L_3e + 1
    .short .L_92 - .L_3e + 1
    .short .L_92 - .L_3e + 1
    .short .L_92 - .L_3e + 1
    .short .L_92 - .L_3e + 1
.L_6c:
    cmp r0, #0x62
    beq .L_8c
    b .L_98
.L_72:
    cmp r0, #0x65
    bgt .L_80
    cmp r0, #0x65
    bge .L_8c
    cmp r0, #0x64
    beq .L_8c
    b .L_98
.L_80:
    cmp r0, #0x66
    beq .L_8c
    b .L_98
.L_86:
    sub r0, #0x30
    add r4, r4, r0
    b .L_a2
.L_8c:
    sub r0, #0x57
    add r4, r4, r0
    b .L_a2
.L_92:
    sub r0, #0x37
    add r4, r4, r0
    b .L_a2
.L_98:
    mov r0, #0x0
    add sp, #0xc
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_a2:
    add r0, r5, #0x0
    mov r1, #0x2
    bl func_020b377c
    cmp r1, #0x0
    bne .L_b2
    lsl r4, r4, #0x4
    b .L_be
.L_b2:
    add r0, r5, #0x0
    mov r1, #0x2
    bl func_020b377c
    strb r4, [r6, r0]
    ldr r4, [sp, #0x4]
.L_be:
    add r5, r5, #0x1
    ldr r0, [sp]
    cmp r5, r0
    blt .L_16
.L_c6:
    mov r0, #0x1
    add sp, #0xc
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
