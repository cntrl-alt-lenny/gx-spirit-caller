; func_ov004_021e3c54 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0220a390
        .extern data_ov004_022938b4
        .extern func_0209445c
        .extern func_ov004_021e3944
        .extern func_ov004_021e3bd4
        .extern func_ov004_021fdad8
        .extern func_ov004_021fdb14
        .extern func_ov004_02200900
        .global func_ov004_021e3c54
        .arm
func_ov004_021e3c54:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    ldr r0, [r1, r0, lsl #0x2]
    bl func_ov004_021e3944
    mov r1, #0x0
    mov r2, #0x4
    bl func_ov004_021fdb14
    ldr r1, _LIT1
    mov r4, r0
    ldr r1, [r1]
    mov r2, #0xc0
    bl func_0209445c
    mov r0, r4
    bl func_ov004_021fdad8
    mov r0, #0x1
    ldr r1, _LIT2
    mov r2, #0x0
    mov r3, #0x78
    bl func_ov004_02200900
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_0220a390
_LIT1: .word data_ov004_022938b4
_LIT2: .word func_ov004_021e3bd4
