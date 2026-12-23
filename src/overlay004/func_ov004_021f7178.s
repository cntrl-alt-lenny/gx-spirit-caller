; func_ov004_021f7178 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c20
        .extern func_ov004_021f7148
        .extern func_ov004_02200b60
        .global func_ov004_021f7178
        .arm
func_ov004_021f7178:
    stmdb sp!, {r4, lr}
    add r4, r0, r1, lsl #0x5
    mov r0, r2, lsl #0x5
    ldr ip, _LIT0
    add lr, r0, #0x5000000
    ldr r1, _LIT1
    mov r0, #0x1
    mov r2, #0x0
    mov r3, #0x78
    str r4, [ip]
    str lr, [ip, #0x4]
    bl func_ov004_02200b60
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293c20
_LIT1: .word func_ov004_021f7148
