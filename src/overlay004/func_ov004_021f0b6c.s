; func_ov004_021f0b6c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bd0
        .extern func_0208bde0
        .global func_ov004_021f0b6c
        .arm
func_ov004_021f0b6c:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, r0
    ldrh r0, [r1]
    mov r1, #0x1d
    bl func_0208bde0
    add r0, r0, r4
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293bd0
