; func_ov004_021df3b0 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .global func_ov004_021df3b0
        .thumb
func_ov004_021df3b0:
    push {r4, r5}
    add r2, r0, #0x0
    lsl r1, r1, #0x18
    lsr r4, r1, #0x18
    mov r1, #0xf0
    add r3, r4, #0x0
    and r3, r1
    asr r3, r3, #0x4
    mov r5, #0x0
    mov r1, #0xf
    and r4, r1
.L_16:
    cmp r3, #0x9
    bgt .L_22
    add r3, #0x30
    strb r3, [r2]
    add r2, r2, #0x1
    b .L_28
.L_22:
    add r3, #0x37
    strb r3, [r2]
    add r2, r2, #0x1
.L_28:
    add r3, r4, #0x0
    add r5, r5, #0x1
    cmp r5, #0x2
    blt .L_16
    mov r1, #0x0
    strb r1, [r2]
    sub r0, r2, r0
    pop {r4, r5}
    bx lr
