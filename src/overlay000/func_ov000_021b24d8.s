; func_ov000_021b24d8 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .global func_ov000_021b24d8
        .arm
func_ov000_021b24d8:
    cmp r0, #0xa
    bgt .L_40
    cmp r0, #0x0
    addge pc, pc, r0, lsl #0x2
    b .L_8c
    b .L_8c
    b .L_8c
    b .L_8c
    b .L_5c
    b .L_54
    b .L_64
    b .L_6c
    b .L_8c
    b .L_4c
    b .L_7c
    b .L_84
.L_40:
    cmp r0, #0x46
    beq .L_74
    b .L_8c
.L_4c:
    mov r0, #0x0
    bx lr
.L_54:
    mov r0, #0x1
    bx lr
.L_5c:
    mov r0, #0x2
    bx lr
.L_64:
    mov r0, #0x3
    bx lr
.L_6c:
    mov r0, #0x4
    bx lr
.L_74:
    mov r0, #0x5
    bx lr
.L_7c:
    mov r0, #0x6
    bx lr
.L_84:
    mov r0, #0x7
    bx lr
.L_8c:
    mov r0, #0x0
    bx lr
