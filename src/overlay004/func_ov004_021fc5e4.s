; func_ov004_021fc5e4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c68
        .extern func_020a05f8
        .extern func_ov004_021fcc10
        .global func_ov004_021fc5e4
        .arm
func_ov004_021fc5e4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x1e00
    bl func_020a05f8
    cmp r0, #0x2
    addeq sp, sp, #0x4
    moveq r0, #0x1
    ldmeqia sp!, {pc}
    bl func_ov004_021fcc10
    mov r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c68
