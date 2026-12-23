; func_ov004_021def34 - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220a0e8
        .extern data_ov004_02292368
        .extern data_ov004_022923a8
        .extern func_ov004_021df218
        .global func_ov004_021def34
        .thumb
func_ov004_021def34:
    push {r4, lr}
    add r4, r0, #0x0
    ldr r0, _LIT0
    ldr r0, [r0]
    str r0, [r4]
    ldr r0, _LIT1
    ldr r1, [r0]
    mov r0, #0x0
    mvn r0, r0
    cmp r1, r0
    bne .L_1a
    str r0, [r4, #0x4]
    b .L_26
.L_1a:
    bl func_ov004_021df218
    ldr r1, _LIT1
    ldr r1, [r1]
    sub r0, r1, r0
    str r0, [r4, #0x4]
.L_26:
    ldr r0, _LIT2
    ldr r0, [r0]
    str r0, [r4, #0x8]
    mov r0, #0x1
    pop {r4}
    pop {r3}
    bx r3
_LIT0: .word data_ov004_02292368
_LIT1: .word data_ov004_0220a0e8
_LIT2: .word data_ov004_022923a8
