; func_ov004_021e26a4 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02292594
        .extern data_ov004_0229264c
        .extern func_02092748
        .extern func_020927b8
        .global func_ov004_021e26a4
        .thumb
func_ov004_021e26a4:
    push {r4, lr}
    add r4, r1, #0x0
    cmp r4, #0x0
    ble .L_26
    ldr r0, _LIT0
    bl func_020927b8
    add r0, r4, #0x0
    ldr r1, _LIT1
    ldr r1, [r1]
    blx r1
    add r4, r0, #0x0
    ldr r0, _LIT0
    bl func_02092748
    add r0, r4, #0x0
    pop {r4}
    pop {r3}
    bx r3
.L_26:
    mov r0, #0x0
    pop {r4}
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word data_ov004_0229264c
_LIT1: .word data_ov004_02292594
