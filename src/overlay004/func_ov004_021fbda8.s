; func_ov004_021fbda8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c68
        .extern func_0209f070
        .extern func_ov004_021fbd48
        .extern func_ov004_021fcc10
        .extern func_ov004_021fcc30
        .global func_ov004_021fbda8
        .arm
func_ov004_021fbda8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x3
    bl func_ov004_021fcc30
    ldr r0, _LIT0
    ldr r1, _LIT1
    ldr r0, [r0]
    mov r2, #0x2
    add r0, r0, #0x80
    bl func_0209f070
    cmp r0, #0x2
    addeq sp, sp, #0x4
    moveq r0, #0x1
    ldmeqia sp!, {pc}
    bl func_ov004_021fcc10
    mov r0, #0xa
    bl func_ov004_021fcc30
    mov r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c68
_LIT1: .word func_ov004_021fbd48
