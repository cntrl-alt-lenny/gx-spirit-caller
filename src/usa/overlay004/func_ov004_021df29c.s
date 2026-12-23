; func_ov004_021df29c - byte-exact Thumb disassembly of USA overlay 4.

        .text
        .global func_ov004_021df29c
        .thumb
func_ov004_021df29c:
    push {r4, r5, r6, r7}
    mov r6, #0x0
    cmp r2, #0x0
    bls .L_2a
.L_8:
    add r3, r6, #0x3
    ldrb r3, [r1, r3]
    lsl r5, r3, #0x18
    add r3, r6, #0x2
    ldrb r3, [r1, r3]
    lsl r4, r3, #0x10
    ldrb r3, [r1, r6]
    add r7, r6, #0x1
    ldrb r7, [r1, r7]
    lsl r7, r7, #0x8
    orr r3, r7
    orr r4, r3
    orr r5, r4
    stmia r0!, {r5}
    add r6, r6, #0x4
    cmp r6, r2
    bcc .L_8
.L_2a:
    pop {r4, r5, r6, r7}
    bx lr
