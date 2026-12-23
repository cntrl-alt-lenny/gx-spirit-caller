; func_ov004_021fb8f8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c68
        .extern func_02093bfc
        .extern func_0209efe8
        .extern func_ov004_021fc2e8
        .extern func_ov004_021fcc30
        .global func_ov004_021fb8f8
        .arm
func_ov004_021fb8f8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x40]
    cmp r0, #0x1
    beq .L_20
    bl func_02093bfc
.L_20:
    mov r0, #0x3
    bl func_ov004_021fcc30
    ldr r0, _LIT1
    bl func_0209efe8
    cmp r0, #0x2
    addeq sp, sp, #0x4
    moveq r0, #0x1
    ldmeqia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021fcc30
    mov r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c68
_LIT1: .word func_ov004_021fc2e8
