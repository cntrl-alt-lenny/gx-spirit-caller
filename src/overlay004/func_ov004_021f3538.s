; func_ov004_021f3538 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .global func_ov004_021f3538
        .arm
func_ov004_021f3538:
    ldr r0, _LIT0
    ldrh r0, [r0]
    and r0, r0, #0x8000
    movs r0, r0, asr #0xf
    movne r0, #0x1
    moveq r0, #0x0
    bx lr
_LIT0: .word 0x027fffa8
