; func_ov004_021ec1b4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293944
        .extern func_ov004_021e349c
        .extern func_ov004_021e7744
        .extern func_ov004_021ebe94
        .extern func_ov004_021ec0dc
        .extern func_ov004_02200900
        .global func_ov004_021ec1b4
        .arm
func_ov004_021ec1b4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e349c
    mvn r1, #0x1
    cmp r0, r1
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    ldr r1, _LIT0
    mov r0, #0x1
    mov r2, #0x0
    mov r3, #0x78
    bl func_ov004_02200900
    ldr r1, _LIT1
    str r0, [r1]
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021ebe94
_LIT1: .word data_ov004_02293944
_LIT2: .word func_ov004_021ec0dc
