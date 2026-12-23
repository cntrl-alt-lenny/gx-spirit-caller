; func_ov004_021deb40 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern OS_DisableIrq
        .extern OS_RestoreIrq
        .extern data_ov004_02292558
        .extern func_0207be90
        .global func_ov004_021deb40
        .thumb
func_ov004_021deb40:
    push {r4, lr}
    bl OS_DisableIrq
    add r4, r0, #0x0
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x5
    bne .L_32
    mov r0, #0x0
    add r1, r0, #0x0
    add r2, r0, #0x0
    bl func_0207be90
    cmp r0, #0x3
    bne .L_32
    mov r1, #0x4
    ldr r0, _LIT0
    str r1, [r0]
    add r0, r4, #0x0
    bl OS_RestoreIrq
    mov r0, #0x1
    pop {r4}
    pop {r3}
    bx r3
.L_32:
    add r0, r4, #0x0
    bl OS_RestoreIrq
    mov r0, #0x0
    pop {r4}
    pop {r3}
    bx r3
_LIT0: .word data_ov004_02292558
