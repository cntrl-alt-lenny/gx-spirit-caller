; func_ov004_021fc8dc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a08
        .extern func_ov004_021fc7b0
        .extern func_ov004_021fc86c
        .extern func_ov004_021fc9b0
        .extern func_ov004_021fc9d0
        .global func_ov004_021fc8dc
        .arm
func_ov004_021fc8dc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldrh r0, [r0, #0x2]
    cmp r0, #0x0
    beq .L_28
    bl func_ov004_021fc9b0
    mov r0, #0x9
    bl func_ov004_021fc9d0
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_28:
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x1000
    ldr r0, [r0, #0x3ac]
    cmp r0, #0x0
    beq .L_60
    bl func_ov004_021fc86c
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021fc9d0
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_60:
    bl func_ov004_021fc7b0
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021fc9d0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a08
