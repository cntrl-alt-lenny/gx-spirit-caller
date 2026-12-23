; func_ov004_021f5f50 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02209614
        .extern func_ov004_021e76cc
        .extern func_ov004_021e7744
        .extern func_ov004_021f5f08
        .extern func_ov004_021fa638
        .extern func_ov004_021feac4
        .global func_ov004_021f5f50
        .arm
func_ov004_021f5f50:
    stmdb sp!, {lr}
    sub sp, sp, #0x14
    ldr r0, _LIT0
    add r3, sp, #0x8
    ldmia r0, {r0, r1, r2}
    stmia r3, {r0, r1, r2}
    mov r0, #0x1
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x14
    ldmneia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x14
    ldmneia sp!, {pc}
    add r1, sp, #0x4
    mov r0, #0x0
    bl func_ov004_021e76cc
    mov r0, #0x0
    str r0, [sp]
    mov r1, #0x1
    ldr r3, [sp, #0x4]
    add r0, sp, #0x8
    ldr r0, [r0, r3, lsl #0x2]
    mov r2, r1
    mvn r3, #0x0
    bl func_ov004_021fa638
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x14
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02209614
_LIT1: .word func_ov004_021f5f08
