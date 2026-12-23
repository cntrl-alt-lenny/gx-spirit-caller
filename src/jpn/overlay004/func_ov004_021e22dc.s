; func_ov004_021e22dc - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02292334
        .extern data_ov004_02292370
        .extern data_ov004_02292384
        .extern data_ov004_0229238c
        .extern data_ov004_022923a0
        .extern func_02091680
        .extern func_ov004_021e23b0
        .extern func_ov004_021e23ec
        .extern func_ov004_021e242c
        .extern func_ov004_021e24d4
        .global func_ov004_021e22dc
        .thumb
func_ov004_021e22dc:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x4
    add r6, r0, #0x0
    mov r5, #0x1
    ldr r0, _LIT0
    str r6, [r0]
    bl func_ov004_021e242c
    mov r0, #0xd0
    add r7, r6, #0x0
    mul r7, r0
    ldr r0, _LIT1
    add r1, r7, r0
    mov r0, #0xc0
    mul r6, r0
    add r0, r1, r6
    ldr r1, _LIT2
    ldr r1, [r1]
    blx r1
    ldr r1, _LIT3
    str r0, [r1]
    cmp r0, #0x0
    bne .L_3a
    mov r0, #0x0
    mvn r0, r0
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_3a:
    mov r3, #0x1f
    add r1, r0, r3
    bic r1, r3
    ldr r0, _LIT4
    str r1, [r0]
    ldr r0, _LIT5
    add r2, r7, r0
    add r0, r1, r2
    add r6, r0, r3
    bic r6, r3
    ldr r0, _LIT6
    str r6, [r0]
    ldr r0, _LIT7
    bl func_ov004_021e24d4
    cmp r0, #0x0
    bne .L_68
    lsl r0, r5, #0x0
    mvn r0, r0
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_68:
    mov r0, #0xa
    bl func_02091680
    bl func_ov004_021e23ec
    cmp r0, #0x0
    beq .L_9a
    mov r7, #0x0
    mov r1, #0x1
    mvn r6, r1
.L_7c:
    cmp r0, #0x4
    beq .L_92
    cmp r0, #0x5
    beq .L_92
    cmp r0, #0x6
    bne .L_8e
    add r5, r7, #0x0
    mov r4, #0x1
    b .L_92
.L_8e:
    add r5, r7, #0x0
    add r4, r6, #0x0
.L_92:
    bl func_ov004_021e23ec
    cmp r0, #0x0
    bne .L_7c
.L_9a:
    cmp r5, #0x0
    bne .L_68
    add r0, r4, #0x0
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
_LIT0: .word data_ov004_022923a0
_LIT1: .word 0x000024d0
_LIT2: .word data_ov004_02292334
_LIT3: .word data_ov004_02292384
_LIT4: .word data_ov004_02292370
_LIT5: .word 0x00002490
_LIT6: .word data_ov004_0229238c
_LIT7: .word func_ov004_021e23b0
