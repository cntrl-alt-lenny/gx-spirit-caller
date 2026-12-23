; func_ov004_021f7054 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939bc
        .extern func_0209445c
        .extern func_ov004_021f6f54
        .extern func_ov004_021ff71c
        .extern func_ov004_02200900
        .global func_ov004_021f7054
        .arm
func_ov004_021f7054:
    stmdb sp!, {r4, lr}
    mov r4, r0
    ldr r0, _LIT0
    mov r1, #0x4
    bl func_ov004_021ff71c
    mov ip, r0
    ldr r3, _LIT1
    mov r0, r4
    add r1, ip, #0x4
    mov r2, #0x600
    str ip, [r3]
    bl func_0209445c
    ldr r1, _LIT2
    mov r0, #0x1
    mov r2, #0x0
    mov r3, #0x78
    bl func_ov004_02200900
    ldr r1, _LIT1
    ldr r1, [r1]
    str r0, [r1]
    ldmia sp!, {r4, pc}
_LIT0: .word 0x00000608
_LIT1: .word data_ov004_022939bc
_LIT2: .word func_ov004_021f6f54
