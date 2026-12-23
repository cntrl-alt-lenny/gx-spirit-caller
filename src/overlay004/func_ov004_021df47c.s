; func_ov004_021df47c - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .global func_ov004_021df47c
        .thumb
func_ov004_021df47c:
    mov r3, #0x0
    cmp r2, #0x0
    bls .L_14
    lsl r1, r1, #0x18
    asr r1, r1, #0x18
.L_a:
    strb r1, [r0]
    add r0, r0, #0x1
    add r3, r3, #0x1
    cmp r3, r2
    bcc .L_a
.L_14:
    bx lr
