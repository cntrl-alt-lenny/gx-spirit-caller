; func_ov004_021e3e1c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022938b8
        .extern func_ov004_021ff6cc
        .extern func_ov004_022000b0
        .extern func_ov004_02200840
        .global func_ov004_021e3e1c
        .arm
func_ov004_021e3e1c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    ldr r1, [r0, #0x4]
    mov r0, #0x0
    bl func_ov004_02200840
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0]
    bl func_ov004_022000b0
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022938b8
