; func_ov004_021df3ec - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0229259c
        .global func_ov004_021df3ec
        .thumb
func_ov004_021df3ec:
    push {lr}
    sub sp, #0x4
    ldr r1, _LIT0
    ldr r1, [r1]
    blx r1
    add sp, #0x4
    pop {r3}
    bx r3
_LIT0: .word data_ov004_0229259c
