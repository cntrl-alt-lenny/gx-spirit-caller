; func_ov004_021ec230 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293ba4
        .extern func_ov004_021e3620
        .extern func_ov004_021e7958
        .extern func_ov004_021ec1c0
        .extern func_ov004_021feaa8
        .extern func_ov004_02200aa0
        .global func_ov004_021ec230
        .arm
func_ov004_021ec230:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e3620
    ldr r0, _LIT0
    ldr r1, [r0]
    cmp r1, #0x0
    beq .L_24
    mov r0, #0x1
    bl func_ov004_02200aa0
.L_24:
    mov r0, #0x8
    bl func_ov004_021feaa8
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293ba4
_LIT1: .word func_ov004_021ec1c0
