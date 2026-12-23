; func_ov004_021e195c - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern func_02093a20
        .global func_ov004_021e195c
        .thumb
func_ov004_021e195c:
    push {lr}
    sub sp, #0x4
    bl func_02093a20
    mov r0, #0x1
    add sp, #0x4
    pop {r3}
    bx r3
