; func_ov004_021e32ec - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02208d08
        .extern data_ov004_02293868
        .extern func_ov004_021e3290
        .extern func_ov004_021e3360
        .extern func_ov004_021fdf18
        .extern func_ov004_0220086c
        .global func_ov004_021e32ec
        .arm
func_ov004_021e32ec:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    add r2, sp, #0x0
    ldr r0, [r0, #0x8]
    add r3, sp, #0x4
    mov r1, #0x0
    bl func_ov004_021fdf18
    ldr r0, [sp, #0x4]
    sub r0, r0, #0x4
    str r0, [sp, #0x4]
    bl func_ov004_021e3360
    ldr r0, _LIT1
    ldr r1, [sp, #0x4]
    ldrh r0, [r0, #0x2]
    cmp r1, r0
    addgt sp, sp, #0x8
    ldmgtia sp!, {r4, pc}
    bl func_ov004_021e3360
    ldr r1, _LIT2
    mov r0, r4
    bl func_ov004_0220086c
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293868
_LIT1: .word data_ov004_02208d08
_LIT2: .word func_ov004_021e3290
