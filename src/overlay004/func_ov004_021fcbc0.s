; func_ov004_021fcbc0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c68
        .extern func_0209eee0
        .extern func_ov004_021fcb3c
        .extern func_ov004_021fcc10
        .extern func_ov004_021fcc30
        .global func_ov004_021fcbc0
        .arm
func_ov004_021fcbc0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x3
    bl func_ov004_021fcc30
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldr r1, [r1]
    bl func_0209eee0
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
_LIT1: .word func_ov004_021fcb3c
