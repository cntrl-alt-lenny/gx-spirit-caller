; func_ov004_021ff9a0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c88
        .extern func_0207d494
        .extern func_020905dc
        .extern func_02090624
        .extern func_02093bfc
        .global func_ov004_021ff9a0
        .arm
func_ov004_021ff9a0:
    stmdb sp!, {r4, r5, r6, lr}
    mov r6, r0
    mov r0, #0x1
    mov r5, r1
    bl func_020905dc
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    mov r1, r6
    mov r2, r5
    bl func_0207d494
    movs r5, r0
    bne .L_38
    bl func_02093bfc
.L_38:
    mov r0, r4
    bl func_02090624
    mov r0, r5
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_02293c88
