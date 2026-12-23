; func_ov004_021f5dbc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220ad80
        .extern func_0208fa40
        .extern func_ov004_021e38fc
        .global func_ov004_021f5dbc
        .arm
func_ov004_021f5dbc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r1, _LIT1
    bl func_ov004_021e38fc
    ldr ip, _LIT2
    ldr r3, _LIT3
    ldrh r0, [ip]
    ldr r2, _LIT4
    ldr r1, _LIT5
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [ip]
    ldrh r0, [r3]
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [r3]
    ldrh r0, [r2]
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [r2]
    ldrh r0, [r1]
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [r1]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0220ad80
_LIT1: .word func_0208fa40
_LIT2: .word 0x04001008
_LIT3: .word 0x0400100a
_LIT4: .word 0x0400000a
_LIT5: .word 0x0400000c
