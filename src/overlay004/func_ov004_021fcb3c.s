; func_ov004_021fcb3c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c68
        .extern func_ov004_021fca10
        .extern func_ov004_021fcacc
        .extern func_ov004_021fcc10
        .extern func_ov004_021fcc30
        .global func_ov004_021fcb3c
        .arm
func_ov004_021fcb3c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldrh r0, [r0, #0x2]
    cmp r0, #0x0
    beq .L_28
    bl func_ov004_021fcc10
    mov r0, #0x9
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_28:
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x1000
    ldr r0, [r0, #0x3ac]
    cmp r0, #0x0
    beq .L_60
    bl func_ov004_021fcacc
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_60:
    bl func_ov004_021fca10
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c68
