; func_ov004_021fcacc - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c68
        .extern func_020a08f4
        .extern func_ov004_021fca84
        .extern func_ov004_021fcc10
        .extern func_ov004_021fcc30
        .global func_ov004_021fcacc
        .arm
func_ov004_021fcacc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x3
    bl func_ov004_021fcc30
    ldr r0, _LIT0
    ldr r1, [r0]
    add r0, r1, #0x1000
    ldr r2, [r0, #0x3ac]
    add r0, r1, #0x13c0
    blx r2
    ldr r2, _LIT0
    mov r1, r0
    ldr r2, [r2]
    ldr r0, _LIT1
    add r2, r2, #0x13c0
    bl func_020a08f4
    cmp r0, #0x2
    addeq sp, sp, #0x4
    moveq r0, #0x1
    ldmeqia sp!, {pc}
    bl func_ov004_021fcc10
    mov r0, #0x9
    bl func_ov004_021fcc30
    mov r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c68
_LIT1: .word func_ov004_021fca84
