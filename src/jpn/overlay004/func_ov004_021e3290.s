; func_ov004_021e3290 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293868
        .extern func_ov004_021e3100
        .extern func_ov004_0220086c
        .global func_ov004_021e3290
        .arm
func_ov004_021e3290:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mvn r3, #0x0
    ldr r2, [r1]
    strb r3, [r2, #0x16]
    ldr r3, [r1]
    ldrh r2, [r3, #0x14]
    add r2, r2, #0x1
    strh r2, [r3, #0x14]
    ldr r3, [r1]
    ldrh r1, [r3, #0x14]
    cmp r1, #0x4
    addcc sp, sp, #0x4
    ldmccia sp!, {pc}
    ldr r1, _LIT1
    mov r2, #0x0
    strh r2, [r3, #0x14]
    bl func_ov004_0220086c
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293868
_LIT1: .word func_ov004_021e3100
