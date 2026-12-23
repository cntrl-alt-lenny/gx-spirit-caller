; func_ov004_021e267c - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern OS_DisableIrq
        .extern OS_RestoreIrq
        .extern data_ov004_0229235c
        .extern func_0207bde0
        .extern func_ov004_021e287c
        .global func_ov004_021e267c
        .thumb
func_ov004_021e267c:
    push {r4, lr}
    bl OS_DisableIrq
    add r4, r0, #0x0
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x3
    bne .L_3a
    bl func_0207bde0
    cmp r0, #0x3
    beq .L_26
    add r0, r4, #0x0
    bl OS_RestoreIrq
    mov r0, #0x0
    pop {r4}
    pop {r3}
    bx r3
.L_26:
    mov r1, #0x2
    ldr r0, _LIT0
    str r1, [r0]
    add r0, r4, #0x0
    bl OS_RestoreIrq
    mov r0, #0x1
    pop {r4}
    pop {r3}
    bx r3
.L_3a:
    bl func_ov004_021e287c
    cmp r0, #0x1
    bne .L_56
    mov r1, #0x2
    ldr r0, _LIT0
    str r1, [r0]
    add r0, r4, #0x0
    bl OS_RestoreIrq
    mov r0, #0x1
    pop {r4}
    pop {r3}
    bx r3
.L_56:
    add r0, r4, #0x0
    bl OS_RestoreIrq
    mov r0, #0x0
    pop {r4}
    pop {r3}
    bx r3
_LIT0: .word data_ov004_0229235c
