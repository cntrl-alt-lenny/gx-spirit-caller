; func_ov004_021ff024 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209a48
        .extern data_ov004_02293c84
        .extern func_0208df60
        .extern func_0209448c
        .extern func_ov004_021ff92c
        .extern func_ov004_02200aa0
        .global func_ov004_021ff024
        .arm
func_ov004_021ff024:
    stmdb sp!, {r4, lr}
    mov r4, r0
    ldr r1, [r4, #0x34]
    mov r0, #0x1
    bl func_ov004_02200aa0
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldr r1, [r1]
    add r0, r1, r0
    cmp r4, r0
    bne .L_54
    bl func_0208df60
    ldr r2, _LIT2
    mov r1, r0
    ldrh r3, [r2]
    ldrh r2, [r2, #0x2]
    mov r0, #0x0
    mul r2, r3, r2
    mov r2, r2, lsl #0x5
    bl func_0209448c
    b .L_78
.L_54:
    bl func_0208df60
    ldr r2, _LIT2
    mov r1, r0
    ldrh r3, [r2, #0x4]
    ldrh r2, [r2, #0x6]
    mov r0, #0x0
    mul r2, r3, r2
    mov r2, r2, lsl #0x5
    bl func_0209448c
.L_78:
    add r0, r4, #0x30
    bl func_ov004_021ff92c
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293c84
_LIT1: .word 0x00000718
_LIT2: .word data_ov004_02209a48
