; func_ov004_021df42c - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern _ll_udiv
        .extern func_020930b0
        .global func_ov004_021df42c
        .thumb
func_ov004_021df42c:
    push {lr}
    sub sp, #0x4
    bl func_020930b0
    lsr r2, r0, #0x1a
    lsl r1, r1, #0x6
    orr r1, r2
    lsl r0, r0, #0x6
    ldr r2, _LIT0
    mov r3, #0x0
    bl _ll_udiv
    add sp, #0x4
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word 0x000082ea
