; func_ov004_021fedc4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022097e8
        .extern data_ov004_02293a24
        .extern func_0208de78
        .extern func_02094398
        .extern func_ov004_021ff6cc
        .extern func_ov004_02200840
        .global func_ov004_021fedc4
        .arm
func_ov004_021fedc4:
    stmdb sp!, {r4, lr}
    mov r4, r0
    ldr r1, [r4, #0x34]
    mov r0, #0x1
    bl func_ov004_02200840
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldr r1, [r1]
    add r0, r1, r0
    cmp r4, r0
    bne .L_54
    bl func_0208de78
    ldr r2, _LIT2
    mov r1, r0
    ldrh r3, [r2]
    ldrh r2, [r2, #0x2]
    mov r0, #0x0
    mul r2, r3, r2
    mov r2, r2, lsl #0x5
    bl func_02094398
    b .L_78
.L_54:
    bl func_0208de78
    ldr r2, _LIT2
    mov r1, r0
    ldrh r3, [r2, #0x4]
    ldrh r2, [r2, #0x6]
    mov r0, #0x0
    mul r2, r3, r2
    mov r2, r2, lsl #0x5
    bl func_02094398
.L_78:
    add r0, r4, #0x30
    bl func_ov004_021ff6cc
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293a24
_LIT1: .word 0x00000718
_LIT2: .word data_ov004_022097e8
