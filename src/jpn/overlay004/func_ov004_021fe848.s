; func_ov004_021fe848 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a20
        .extern func_ov004_021fe804
        .extern func_ov004_02200900
        .global func_ov004_021fe848
        .arm
func_ov004_021fe848:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r5, r0
    ldr r4, [r1]
    ldrb r0, [r4, #0x9]
    cmp r0, #0x0
    addne sp, sp, #0x4
    movne r0, #0x0
    ldmneia sp!, {r4, r5, pc}
    ldr r1, _LIT1
    mov r2, r4
    mov r0, #0x1
    mov r3, #0xc8
    bl func_ov004_02200900
    str r0, [r4]
    mov r0, #0x0
    strh r0, [r4, #0x4]
    strh r5, [r4, #0x6]
    mov r0, #0x1
    strb r0, [r4, #0x9]
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293a20
_LIT1: .word func_ov004_021fe804
