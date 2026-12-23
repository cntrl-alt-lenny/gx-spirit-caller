; func_ov004_021e340c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293868
        .global func_ov004_021e340c
        .arm
func_ov004_021e340c:
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r0, [r0]
    strb r1, [r0, #0x18]
    bx lr
_LIT0: .word data_ov004_02293868
