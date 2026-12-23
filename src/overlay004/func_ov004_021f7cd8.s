; func_ov004_021f7cd8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220988c
        .extern data_ov004_02293c2c
        .extern func_020a7440
        .global func_ov004_021f7cd8
        .arm
func_ov004_021f7cd8:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    ldr r1, _LIT0
    mov r4, #0x0
    ldr r1, [r1]
    mov r8, r4
    add r1, r1, #0x1300
    str r1, [r0]
    ldr r7, [r0]
    ldr r6, _LIT1
    mov r5, #0x6
.L_28:
    mov r1, r6
    mov r2, r5
    add r0, r7, #0x20
    bl func_020a7440
    cmp r0, #0x0
    add r8, r8, #0x1
    addne r4, r4, #0x1
    cmp r8, #0x14
    add r7, r7, #0x2a
    blt .L_28
    mov r0, r4
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_02293c2c
_LIT1: .word data_ov004_0220988c
