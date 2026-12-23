; func_ov004_021faa50 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939e8
        .global func_ov004_021faa50
        .arm
func_ov004_021faa50:
    ldr r1, _LIT0
    mov r2, #0x1
    ldr r3, [r1]
    mov r1, r2, lsl r0
    ldrh r2, [r3, #0x2]
    ands r1, r2, r1
    subne r1, r0, #0x1
    addne r2, r3, #0xe
    movne r0, #0x1e
    mlane r0, r1, r0, r2
    moveq r0, #0x0
    bx lr
_LIT0: .word data_ov004_022939e8
