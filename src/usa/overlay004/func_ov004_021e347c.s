; func_ov004_021e347c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293868
        .global func_ov004_021e347c
        .arm
func_ov004_021e347c:
    ldr r2, _LIT0
    mvn r1, #0x0
    ldr r3, [r2]
    ldrsb r2, [r3, #0x16]
    cmp r2, r1
    streqb r0, [r3, #0x16]
    bx lr
_LIT0: .word data_ov004_02293868
