; func_ov004_021e2460 - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0229233c
        .extern data_ov004_022923ec
        .extern func_02092660
        .extern func_020926d0
        .global func_ov004_021e2460
        .thumb
func_ov004_021e2460:
    push {r4, lr}
    add r4, r1, #0x0
    cmp r4, #0x0
    beq .L_20
    cmp r2, #0x0
    ble .L_20
    ldr r0, _LIT0
    bl func_020926d0
    add r0, r4, #0x0
    ldr r1, _LIT1
    ldr r1, [r1]
    blx r1
    ldr r0, _LIT0
    bl func_02092660
.L_20:
    pop {r4}
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word data_ov004_022923ec
_LIT1: .word data_ov004_0229233c
