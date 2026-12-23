; func_ov004_021fadb0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c48
        .extern data_ov004_02293c4c
        .global func_ov004_021fadb0
        .arm
func_ov004_021fadb0:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r2, _LIT0
    ldr r1, _LIT1
    ldr r2, [r2]
    add r5, r2, #0x2
    add r4, r2, #0x4
    add lr, r2, #0x6
    add ip, r2, #0x8
    add r3, r2, #0xa
    add r2, r2, #0xc
    str r5, [r1]
    str r4, [r1, #0x4]
    str lr, [r1, #0x8]
    str ip, [r1, #0xc]
    str r3, [r1, #0x10]
    str r2, [r1, #0x14]
    ldr r0, [r1, r0, lsl #0x2]
    ldrh r0, [r0]
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293c48
_LIT1: .word data_ov004_02293c4c
