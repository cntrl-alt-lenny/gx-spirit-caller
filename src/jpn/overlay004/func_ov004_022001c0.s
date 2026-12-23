; func_ov004_022001c0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a50
        .extern func_02094410
        .extern func_ov004_021fe790
        .extern func_ov004_021ff740
        .extern func_ov004_02200170
        .extern func_ov004_02200900
        .global func_ov004_022001c0
        .arm
func_ov004_022001c0:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    ldr r0, _LIT0
    mov r1, #0x4
    bl func_ov004_021ff740
    mov r1, r0
    ldr r3, _LIT1
    mov r0, #0x200
    mov r2, #0x800
    str r1, [r3]
    bl func_02094410
    mov r6, #0x0
    mov r5, r6
    ldr r7, _LIT1
    mov r4, #0x40
    mov r8, #0x8
.L_3c:
    ldr r1, [r7]
    mov r0, r4
    mov r2, r8
    add r1, r1, r5
    bl func_ov004_021fe790
    ldr r1, [r7]
    add r5, r5, #0x400
    add r1, r1, r6, lsl #0x2
    add r6, r6, #0x1
    str r0, [r1, #0x800]
    cmp r6, #0x2
    blt .L_3c
    ldr r1, _LIT2
    mov r0, #0x1
    mov r2, #0x0
    mov r3, #0xc8
    bl func_ov004_02200900
    ldr r1, _LIT1
    ldr r1, [r1]
    str r0, [r1, #0x808]
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word 0x0000080c
_LIT1: .word data_ov004_02293a50
_LIT2: .word func_ov004_02200170
