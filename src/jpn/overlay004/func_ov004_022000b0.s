; func_ov004_022000b0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a50
        .extern func_ov004_021fe70c
        .global func_ov004_022000b0
        .arm
func_ov004_022000b0:
    mov r1, r0
    ldr r3, [r1]
    ldr r0, _LIT0
    ldr r2, _LIT1
    and r0, r3, r0
    orr r0, r0, #0x200
    str r0, [r1]
    ldr r2, [r2]
    mov r3, #0x0
    add r0, r2, #0x400
    cmp r1, r0
    movcs r3, #0x1
    add r0, r2, r3, lsl #0x2
    ldr ip, _LIT2
    ldr r0, [r0, #0x800]
    bx ip
_LIT0: .word 0xc1fffcff
_LIT1: .word data_ov004_02293a50
_LIT2: .word func_ov004_021fe70c
