; func_ov004_021f8968 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939d4
        .extern func_02087db8
        .global func_ov004_021f8968
        .arm
func_ov004_021f8968:
    ldr r2, _LIT0
    mov r1, r0
    ldr r0, [r2]
    ldr ip, _LIT1
    add r0, r0, #0x90
    bx ip
_LIT0: .word data_ov004_022939d4
_LIT1: .word func_02087db8
