; func_ov004_021e23b0 - byte-exact Thumb disassembly of USA overlay 4.

        .text
        .extern data_ov004_02292398
        .extern data_ov004_0229239c
        .extern data_ov004_022923cc
        .global func_ov004_021e23b0
        .thumb
func_ov004_021e23b0:
    push {r4}
    sub sp, #0x4
    ldr r1, _LIT0
    ldr r2, [r1]
    ldr r1, _LIT1
    ldr r3, [r1]
    add r4, r3, #0x1
    cmp r4, r2
    beq .L_28
    add r2, r2, #0x3
    cmp r3, r2
    beq .L_28
    lsl r3, r3, #0x2
    ldr r2, _LIT2
    str r0, [r2, r3]
    str r4, [r1]
    cmp r4, #0x4
    blt .L_28
    mov r0, #0x0
    str r0, [r1]
.L_28:
    add sp, #0x4
    pop {r4}
    bx lr
    .short 0x46c0
_LIT0: .word data_ov004_0229239c
_LIT1: .word data_ov004_02292398
_LIT2: .word data_ov004_022923cc
