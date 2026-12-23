; func_ov004_021e0da0 - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220a0e8
        .extern data_ov004_02292368
        .extern data_ov004_022923a8
        .extern func_ov004_021def00
        .extern func_ov004_021e0de0
        .extern func_ov004_021e20c0
        .global func_ov004_021e0da0
        .thumb
func_ov004_021e0da0:
    push {r4, lr}
    bl func_ov004_021e0de0
    add r4, r0, #0x0
    ldr r0, _LIT0
    str r4, [r0]
    bl func_ov004_021e20c0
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
    bl func_ov004_021def00
    pop {r4}
    pop {r3}
    bx r3
_LIT0: .word data_ov004_022923a8
_LIT1: .word data_ov004_02292368
_LIT2: .word data_ov004_0220a0e8
