; func_ov004_021fc86c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a08
        .extern func_020a0800
        .extern func_ov004_021fc824
        .extern func_ov004_021fc9b0
        .extern func_ov004_021fc9d0
        .global func_ov004_021fc86c
        .arm
func_ov004_021fc86c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x3
    bl func_ov004_021fc9d0
    ldr r0, _LIT0
    ldr r1, [r0]
    add r0, r1, #0x1000
    ldr r2, [r0, #0x3ac]
    add r0, r1, #0x13c0
    blx r2
    ldr r2, _LIT0
    mov r1, r0
    ldr r2, [r2]
    ldr r0, _LIT1
    add r2, r2, #0x13c0
    bl func_020a0800
    cmp r0, #0x2
    addeq sp, sp, #0x4
    moveq r0, #0x1
    ldmeqia sp!, {pc}
    bl func_ov004_021fc9b0
    mov r0, #0x9
    bl func_ov004_021fc9d0
    mov r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a08
_LIT1: .word func_ov004_021fc824
