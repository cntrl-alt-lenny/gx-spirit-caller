; func_ov004_021fe684 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a18
        .extern func_ov004_021fdb14
        .global func_ov004_021fe684
        .arm
func_ov004_021fe684:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    mov r4, r0
    mov r0, r1
    add r1, sp, #0x0
    mov r2, #0x4
    bl func_ov004_021fdb14
    ldr r1, _LIT0
    str r0, [r1, r4, lsl #0x2]
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293a18
