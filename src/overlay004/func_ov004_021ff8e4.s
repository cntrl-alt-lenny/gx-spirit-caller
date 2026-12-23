; func_ov004_021ff8e4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c88
        .extern func_0207d458
        .extern func_020905dc
        .extern func_02090624
        .global func_ov004_021ff8e4
        .arm
func_ov004_021ff8e4:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r5, r0
    mov r0, #0x1
    bl func_020905dc
    cmp r5, #0x0
    mov r4, r0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    ldr r0, _LIT0
    mov r1, r5
    ldr r0, [r0]
    bl func_0207d458
    mov r0, r4
    bl func_02090624
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293c88
