; func_ov004_021def00 - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022923ac
        .extern func_ov004_021def34
        .global func_ov004_021def00
        .thumb
func_ov004_021def00:
    push {lr}
    sub sp, #0xc
    add r0, sp, #0x0
    bl func_ov004_021def34
    add r0, sp, #0x0
    ldr r1, _LIT0
    ldr r1, [r1]
    blx r1
    add sp, #0xc
    pop {r3}
    bx r3
_LIT0: .word data_ov004_022923ac
