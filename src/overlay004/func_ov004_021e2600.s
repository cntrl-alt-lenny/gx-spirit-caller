; func_ov004_021e2600 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern OS_DisableIrq
        .extern OS_RestoreIrq
        .extern data_ov004_022925f8
        .extern data_ov004_022925fc
        .extern data_ov004_0229262c
        .global func_ov004_021e2600
        .thumb
func_ov004_021e2600:
    push {r4, lr}
    bl OS_DisableIrq
    ldr r3, _LIT0
    ldr r1, [r3]
    ldr r2, _LIT1
    ldr r2, [r2]
    cmp r2, r1
    bne .L_16
    mov r4, #0x0
    b .L_28
.L_16:
    lsl r4, r1, #0x2
    ldr r2, _LIT2
    ldr r4, [r2, r4]
    add r1, r1, #0x1
    str r1, [r3]
    cmp r1, #0x4
    blt .L_28
    mov r1, #0x0
    str r1, [r3]
.L_28:
    bl OS_RestoreIrq
    add r0, r4, #0x0
    pop {r4}
    pop {r3}
    bx r3
_LIT0: .word data_ov004_022925fc
_LIT1: .word data_ov004_022925f8
_LIT2: .word data_ov004_0229262c
