; func_ov004_021de63c - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220a0ac
        .extern func_020943b0
        .global func_ov004_021de63c
        .thumb
func_ov004_021de63c:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x4
    add r5, r0, #0x0
    add r4, r1, #0x0
    ldrh r0, [r5, #0xa]
    str r0, [r4]
    add r0, r5, #0x0
    add r0, #0xc
    add r1, r4, #0x4
    mov r2, #0x20
    bl func_020943b0
    ldrh r0, [r5, #0x36]
    str r0, [r4, #0x24]
    add r0, r5, #0x4
    add r1, r4, #0x0
    add r1, #0x30
    mov r2, #0x6
    bl func_020943b0
    mov r2, #0x0
    add r3, r2, #0x0
    ldr r1, _LIT0
.L_2e:
    ldrh r6, [r5, #0x30]
    ldrh r0, [r1]
    and r6, r0
    cmp r6, #0x0
    beq .L_5c
    add r0, r4, r2
    ldrb r7, [r1, #0x2]
    add r6, r0, #0x0
    add r6, #0x3c
    strb r7, [r6]
    ldrh r7, [r5, #0x2e]
    ldrh r6, [r1]
    and r7, r6
    cmp r7, #0x0
    beq .L_5a
    add r6, r0, #0x0
    add r6, #0x3c
    ldrb r7, [r6]
    mov r6, #0x80
    orr r7, r6
    add r0, #0x3c
    strb r7, [r0]
.L_5a:
    add r2, r2, #0x1
.L_5c:
    add r1, r1, #0x4
    add r3, r3, #0x1
    cmp r3, #0xc
    blt .L_2e
    str r2, [r4, #0x38]
    ldrh r0, [r5, #0x32]
    str r0, [r4, #0x4c]
    ldrh r1, [r5, #0x2c]
    mov r0, #0x3
    and r1, r0
    cmp r1, #0x1
    bne .L_80
    mov r0, #0x1
    str r0, [r4, #0x50]
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_80:
    cmp r1, #0x2
    bne .L_90
    mov r0, #0x2
    str r0, [r4, #0x50]
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_90:
    mov r0, #0x0
    str r0, [r4, #0x50]
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
_LIT0: .word data_ov004_0220a0ac
