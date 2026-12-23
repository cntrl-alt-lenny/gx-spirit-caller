; func_ov004_021f090c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293970
        .extern func_0208bcf8
        .global func_ov004_021f090c
        .arm
func_ov004_021f090c:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, r0
    ldrh r0, [r1]
    mov r1, #0x1d
    bl func_0208bcf8
    add r0, r0, r4
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293970
