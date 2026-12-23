; func_ov004_021e0fb4 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220a348
        .extern data_ov004_022925c8
        .extern data_ov004_02292608
        .extern func_ov004_021df114
        .extern func_ov004_021e0ff4
        .extern func_ov004_021e22d4
        .global func_ov004_021e0fb4
        .thumb
func_ov004_021e0fb4:
    push {r4, lr}
    bl func_ov004_021e0ff4
    add r4, r0, #0x0
    ldr r0, _LIT0
    str r4, [r0]
    bl func_ov004_021e22d4
    cmp r4, #0x1
    bne .L_1c
    mov r1, #0x6
    ldr r0, _LIT1
    str r1, [r0]
    b .L_22
.L_1c:
    mov r1, #0x7
    ldr r0, _LIT1
    str r1, [r0]
.L_22:
    mov r0, #0x0
    mvn r1, r0
    ldr r0, _LIT2
    str r1, [r0]
    bl func_ov004_021df114
    pop {r4}
    pop {r3}
    bx r3
_LIT0: .word data_ov004_02292608
_LIT1: .word data_ov004_022925c8
_LIT2: .word data_ov004_0220a348
