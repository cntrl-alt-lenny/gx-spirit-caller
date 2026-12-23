; func_ov004_021e1748 - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern func_02093a20
        .global func_ov004_021e1748
        .thumb
func_ov004_021e1748:
    push {lr}
    sub sp, #0x4
    bl func_02093a20
    mov r0, #0x1
    add sp, #0x4
    pop {r3}
    bx r3
