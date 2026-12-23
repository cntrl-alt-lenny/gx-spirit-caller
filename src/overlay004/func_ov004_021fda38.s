; func_ov004_021fda38 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c6c
        .extern func_02094688
        .extern func_0209e124
        .extern func_ov004_021fc2d4
        .global func_ov004_021fda38
        .arm
func_ov004_021fda38:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0xac8]
    bl func_ov004_021fc2d4
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r0, [r0]
    strb r1, [r0, #0xa90]
    bl func_0209e124
    ldr r3, _LIT0
    mov r2, #0x40
    ldr r1, [r3]
    add r1, r1, #0x600
    strh r0, [r1, #0x48]
    ldr r1, [r3]
    ldr r0, [r1, #0xaa4]
    add r1, r1, #0xa50
    bl func_02094688
    ldr r0, _LIT0
    mov r2, #0x0
    ldr r1, [r0]
    strb r2, [r1, #0xa93]
    ldr r1, [r0]
    str r2, [r1, #0x204]
    ldr r0, [r0]
    add r0, r0, #0x600
    ldrh r1, [r0, #0x48]
    add r1, r1, #0x1
    strh r1, [r0, #0x48]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c6c
