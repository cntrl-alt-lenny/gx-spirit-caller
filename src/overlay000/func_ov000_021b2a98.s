; func_ov000_021b2a98 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_021040ac
        .extern func_020373cc
        .global func_ov000_021b2a98
        .arm
func_ov000_021b2a98:
    stmdb sp!, {r3, lr}
    ldr ip, _LIT0
    mov r2, #0x0
    ldr r0, [ip, #0xb80]
    ldr r1, [ip, #0xb7c]
    sub r3, r2, #0x1
    str r1, [ip, #0xb80]
    mov r1, #0x1
    str r0, [ip, #0xb7c]
    bl func_020373cc
    mov r0, #0x1
    ldmia sp!, {r3, pc}
_LIT0: .word data_021040ac
