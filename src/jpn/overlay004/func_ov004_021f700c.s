; func_ov004_021f700c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939bc
        .global func_ov004_021f700c
        .arm
func_ov004_021f700c:
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r0, [r0]
    strb r1, [r0, #0x604]
    bx lr
_LIT0: .word data_ov004_022939bc
