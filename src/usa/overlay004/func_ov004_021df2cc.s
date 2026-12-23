; func_ov004_021df2cc - byte-exact Thumb disassembly of USA overlay 4.

        .text
        .global func_ov004_021df2cc
        .thumb
func_ov004_021df2cc:
    push {r4, r5}
    mov r3, #0x0
    cmp r2, #0x0
    bls .L_2c
.L_8:
    ldr r4, [r1]
    strb r4, [r0, r3]
    ldr r4, [r1]
    lsr r5, r4, #0x8
    add r4, r3, #0x1
    strb r5, [r0, r4]
    ldr r4, [r1]
    lsr r5, r4, #0x10
    add r4, r3, #0x2
    strb r5, [r0, r4]
    ldr r4, [r1]
    lsr r5, r4, #0x18
    add r4, r3, #0x3
    strb r5, [r0, r4]
    add r1, r1, #0x4
    add r3, r3, #0x4
    cmp r3, r2
    bcc .L_8
.L_2c:
    pop {r4, r5}
    bx lr
