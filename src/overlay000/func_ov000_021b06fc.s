; func_ov000_021b06fc - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c758c
        .global func_ov000_021b06fc
        .arm
func_ov000_021b06fc:
    stmdb sp!, {r3, lr}
    ldr ip, _LIT0
    ldr lr, [ip, #0x30]
    mov lr, lr, lsl #0x18
    mov lr, lr, lsr #0x18
    str lr, [r0]
    ldr r0, [ip, #0x30]
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x18
    str r0, [r1]
    ldr r0, [ip, #0x30]
    mov r0, r0, lsl #0xb
    mov r0, r0, lsr #0x1b
    str r0, [r2]
    ldr r0, [ip, #0x30]
    mov r0, r0, lsl #0x7
    mov r0, r0, lsr #0x1c
    str r0, [r3]
    ldmia sp!, {r3, pc}
_LIT0: .word data_ov000_021c758c
