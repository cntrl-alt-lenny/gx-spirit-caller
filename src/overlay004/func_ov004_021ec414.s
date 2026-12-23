; func_ov004_021ec414 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293ba4
        .extern func_ov004_021e36b0
        .extern func_ov004_021e7958
        .extern func_ov004_021ec0a8
        .extern func_ov004_021ec31c
        .extern func_ov004_02200b60
        .global func_ov004_021ec414
        .arm
func_ov004_021ec414:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e36b0
    mvn r1, #0x1
    cmp r0, r1
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    ldr r1, _LIT0
    mov r0, #0x1
    mov r2, #0x0
    mov r3, #0x78
    bl func_ov004_02200b60
    ldr r1, _LIT1
    str r0, [r1]
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021ec0a8
_LIT1: .word data_ov004_02293ba4
_LIT2: .word func_ov004_021ec31c
