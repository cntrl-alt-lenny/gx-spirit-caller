; func_ov000_021b2acc - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_021040ac
        .extern data_ov000_021c8c8c
        .extern func_020373cc
        .global func_ov000_021b2acc
        .arm
func_ov000_021b2acc:
    stmdb sp!, {r3, lr}
    ldr r0, _LIT0
    ldr ip, _LIT1
    ldr r0, [r0, #0xf88]
    ldr r1, [ip, #0xb7c]
    mov r2, #0x0
    str r1, [ip, #0xb80]
    sub r3, r2, #0x1
    mov r1, #0x1
    str r0, [ip, #0xb7c]
    bl func_020373cc
    mov r0, #0x1
    ldmia sp!, {r3, pc}
_LIT0: .word data_ov000_021c8c8c
_LIT1: .word data_021040ac
