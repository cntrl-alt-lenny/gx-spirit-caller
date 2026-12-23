; func_ov004_021f72b4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c1c
        .extern func_02094550
        .extern func_ov004_021f71b4
        .extern func_ov004_021ff97c
        .extern func_ov004_02200b60
        .global func_ov004_021f72b4
        .arm
func_ov004_021f72b4:
    stmdb sp!, {r4, lr}
    mov r4, r0
    ldr r0, _LIT0
    mov r1, #0x4
    bl func_ov004_021ff97c
    mov ip, r0
    ldr r3, _LIT1
    mov r0, r4
    add r1, ip, #0x4
    mov r2, #0x600
    str ip, [r3]
    bl func_02094550
    ldr r1, _LIT2
    mov r0, #0x1
    mov r2, #0x0
    mov r3, #0x78
    bl func_ov004_02200b60
    ldr r1, _LIT1
    ldr r1, [r1]
    str r0, [r1]
    ldmia sp!, {r4, pc}
_LIT0: .word 0x00000608
_LIT1: .word data_ov004_02293c1c
_LIT2: .word func_ov004_021f71b4
