; func_ov000_021b0b04 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c758c
        .extern func_ov000_021b074c
        .global func_ov000_021b0b04
        .arm
func_ov000_021b0b04:
    ldr r0, _LIT0
    ldr ip, _LIT1
    ldr r1, [r0, #0x28]
    ldr r0, [r0, #0x2c]
    mov r3, r1, lsl #0xc
    mov r2, r0, lsl #0x1b
    mov r1, r1, lsl #0x4
    mov r0, r3, lsr #0x18
    mov r1, r1, lsr #0x18
    mov r2, r2, lsr #0x1b
    bx ip
_LIT0: .word data_ov000_021c758c
_LIT1: .word func_ov000_021b074c
