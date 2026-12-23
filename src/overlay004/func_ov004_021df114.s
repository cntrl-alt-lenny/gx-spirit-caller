; func_ov004_021df114 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0229260c
        .extern func_ov004_021df148
        .global func_ov004_021df114
        .thumb
func_ov004_021df114:
    push {lr}
    sub sp, #0xc
    add r0, sp, #0x0
    bl func_ov004_021df148
    add r0, sp, #0x0
    ldr r1, _LIT0
    ldr r1, [r1]
    blx r1
    add sp, #0xc
    pop {r3}
    bx r3
_LIT0: .word data_ov004_0229260c
