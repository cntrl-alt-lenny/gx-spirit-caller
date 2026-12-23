; func_ov004_021ec274 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293ba4
        .extern func_ov004_021e3620
        .extern func_ov004_021e36b0
        .extern func_ov004_021e7958
        .extern func_ov004_021ebfb4
        .extern func_ov004_02200aac
        .global func_ov004_021ec274
        .arm
func_ov004_021ec274:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e36b0
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    ldr r1, [r0]
    cmp r1, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    mov r0, #0x1
    bl func_ov004_02200aac
    ldr r0, _LIT0
    mov r1, #0x0
    str r1, [r0]
    bl func_ov004_021e3620
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293ba4
_LIT1: .word func_ov004_021ebfb4
