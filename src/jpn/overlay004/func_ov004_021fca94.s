; func_ov004_021fca94 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a0c
        .global func_ov004_021fca94
        .arm
func_ov004_021fca94:
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x100
    ldrh r0, [r0, #0x44]
    bx lr
_LIT0: .word data_ov004_02293a0c
