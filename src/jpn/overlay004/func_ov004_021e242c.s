; func_ov004_021e242c - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern OS_DisableIrq
        .extern OS_RestoreIrq
        .extern data_ov004_02292398
        .extern data_ov004_0229239c
        .extern data_ov004_022923cc
        .global func_ov004_021e242c
        .thumb
func_ov004_021e242c:
    push {lr}
    sub sp, #0x4
    bl OS_DisableIrq
    mov r3, #0x0
    ldr r1, _LIT0
    str r3, [r1]
    ldr r1, _LIT1
    str r3, [r1]
    ldr r2, _LIT2
    add r1, r3, #0x0
.L_16:
    stmia r2!, {r1}
    add r3, r3, #0x1
    cmp r3, #0x4
    blt .L_16
    bl OS_RestoreIrq
    add sp, #0x4
    pop {r3}
    bx r3
_LIT0: .word data_ov004_02292398
_LIT1: .word data_ov004_0229239c
_LIT2: .word data_ov004_022923cc
