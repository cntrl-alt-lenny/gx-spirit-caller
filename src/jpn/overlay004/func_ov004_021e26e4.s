; func_ov004_021e26e4 - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern OS_DisableIrq
        .extern OS_RestoreIrq
        .extern data_ov004_0229235c
        .extern func_0207b7a0
        .global func_ov004_021e26e4
        .thumb
func_ov004_021e26e4:
    push {r4, lr}
    bl OS_DisableIrq
    add r4, r0, #0x0
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x7
    bne .L_2c
    bl func_0207b7a0
    cmp r0, #0x3
    bne .L_2c
    mov r1, #0x4
    ldr r0, _LIT0
    str r1, [r0]
    add r0, r4, #0x0
    bl OS_RestoreIrq
    mov r0, #0x1
    pop {r4}
    pop {r3}
    bx r3
.L_2c:
    add r0, r4, #0x0
    bl OS_RestoreIrq
    mov r0, #0x0
    pop {r4}
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word data_ov004_0229235c
