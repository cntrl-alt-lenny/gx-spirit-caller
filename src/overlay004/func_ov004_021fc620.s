; func_ov004_021fc620 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c68
        .extern func_020a0604
        .extern func_ov004_021fcc10
        .extern func_ov004_021fcc30
        .global func_ov004_021fc620
        .arm
func_ov004_021fc620:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x6
    bl func_ov004_021fcc30
    ldr r0, _LIT0
    mov r1, #0xd
    ldr r0, [r0]
    add r0, r0, #0x1e00
    bl func_020a0604
    cmp r0, #0x2
    addeq sp, sp, #0x4
    moveq r0, #0x1
    ldmeqia sp!, {pc}
    bl func_ov004_021fcc10
    mov r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c68
