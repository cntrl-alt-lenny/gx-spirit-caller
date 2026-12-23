; func_ov004_021ffedc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a48
        .extern data_ov004_02293a4c
        .extern func_02090574
        .extern func_020906cc
        .global func_ov004_021ffedc
        .arm
func_ov004_021ffedc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r2, _LIT0
    mov r1, #0x0
    ldrh r0, [r2]
    ldr r0, _LIT1
    strh r1, [r2]
    ldr r0, [r0]
    bl func_02090574
    ldr r1, _LIT2
    mov r0, #0x1
    ldr r1, [r1]
    bl func_020906cc
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word 0x04000208
_LIT1: .word data_ov004_02293a4c
_LIT2: .word data_ov004_02293a48
