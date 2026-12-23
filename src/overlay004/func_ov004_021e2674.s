; func_ov004_021e2674 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0229259c
        .extern data_ov004_0229264c
        .extern func_02092748
        .extern func_020927b8
        .global func_ov004_021e2674
        .thumb
func_ov004_021e2674:
    push {r4, lr}
    add r4, r1, #0x0
    cmp r4, #0x0
    beq .L_20
    cmp r2, #0x0
    ble .L_20
    ldr r0, _LIT0
    bl func_020927b8
    add r0, r4, #0x0
    ldr r1, _LIT1
    ldr r1, [r1]
    blx r1
    ldr r0, _LIT0
    bl func_02092748
.L_20:
    pop {r4}
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word data_ov004_0229264c
_LIT1: .word data_ov004_0229259c
