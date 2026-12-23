; func_ov004_021e2890 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern OS_DisableIrq
        .extern OS_RestoreIrq
        .extern data_ov004_022925bc
        .extern func_0207bec8
        .extern func_ov004_021e2a90
        .global func_ov004_021e2890
        .thumb
func_ov004_021e2890:
    push {r4, lr}
    bl OS_DisableIrq
    add r4, r0, #0x0
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x3
    bne .L_3a
    bl func_0207bec8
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
    bl func_ov004_021e2a90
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
_LIT0: .word data_ov004_022925bc
