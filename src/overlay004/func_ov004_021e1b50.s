; func_ov004_021e1b50 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e1b7c
        .global func_ov004_021e1b50
        .thumb
func_ov004_021e1b50:
    push {r4, lr}
    add r4, r0, #0x0
    mov r0, #0x0
    strb r0, [r4]
    strb r0, [r4, #0x1]
    strb r0, [r4, #0x2]
    strb r0, [r4, #0x3]
    strb r0, [r4, #0x4]
    strb r0, [r4, #0x5]
    strb r0, [r4, #0x6]
    strb r0, [r4, #0x7]
    add r0, r4, #0x0
    add r0, #0x8
    bl func_ov004_021e1b7c
    sub r0, r0, r4
    add r1, r0, #0x0
    sub r1, #0x8
    strh r1, [r4]
    pop {r4}
    pop {r3}
    bx r3
