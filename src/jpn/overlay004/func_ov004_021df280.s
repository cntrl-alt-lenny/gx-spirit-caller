; func_ov004_021df280 - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .global func_ov004_021df280
        .thumb
func_ov004_021df280:
    push {r4}
    sub sp, #0x4
    mov r4, #0x0
    cmp r2, #0x0
    bls .L_14
.L_a:
    ldrb r3, [r1, r4]
    strb r3, [r0, r4]
    add r4, r4, #0x1
    cmp r4, r2
    bcc .L_a
.L_14:
    add sp, #0x4
    pop {r4}
    bx lr
