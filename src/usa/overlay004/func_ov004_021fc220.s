; func_ov004_021fc220 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a08
        .extern func_020a0504
        .extern func_ov004_021fc9b0
        .extern func_ov004_021fc9d0
        .global func_ov004_021fc220
        .arm
func_ov004_021fc220:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x40]
    cmp r0, #0x6
    addne sp, sp, #0x4
    movne r0, #0x0
    ldmneia sp!, {pc}
    mov r0, #0x3
    bl func_ov004_021fc9d0
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x1e00
    bl func_020a0504
    cmp r0, #0x2
    addeq sp, sp, #0x4
    moveq r0, #0x1
    ldmeqia sp!, {pc}
    bl func_ov004_021fc9b0
    mov r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a08
