; func_ov004_021df130 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02292788
        .extern func_020a7368
        .global func_ov004_021df130
        .thumb
func_ov004_021df130:
    push {lr}
    sub sp, #0x4
    ldr r1, _LIT0
    mov r2, #0xe8
    bl func_020a7368
    mov r0, #0x1
    add sp, #0x4
    pop {r3}
    bx r3
_LIT0: .word data_ov004_02292788
