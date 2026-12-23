; func_ov004_021eb8fc - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293938
        .extern func_ov004_021e7744
        .extern func_ov004_021e80cc
        .extern func_ov004_021ebb0c
        .extern func_ov004_021f8924
        .extern func_ov004_021f8988
        .global func_ov004_021eb8fc
        .arm
func_ov004_021eb8fc:
    stmdb sp!, {r4, lr}
    mov r4, r0
    bl func_ov004_021f8924
    cmp r4, #0x0
    bne .L_2c
    ldr r1, _LIT0
    mov r2, #0x1
    mov r0, #0x10
    strb r2, [r1]
    bl func_ov004_021f8988
    b .L_40
.L_2c:
    ldr r1, _LIT0
    mov r2, #0x2
    mov r0, #0x12
    strb r2, [r1]
    bl func_ov004_021f8988
.L_40:
    mov r0, #0x0
    bl func_ov004_021e80cc
    ldr r0, _LIT1
    bl func_ov004_021e7744
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293938
_LIT1: .word func_ov004_021ebb0c
