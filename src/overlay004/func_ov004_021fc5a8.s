; func_ov004_021fc5a8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_0209f21c
        .extern func_ov004_021fc544
        .extern func_ov004_021fcc10
        .extern func_ov004_021fcc30
        .global func_ov004_021fc5a8
        .arm
func_ov004_021fc5a8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x3
    bl func_ov004_021fcc30
    ldr r0, _LIT0
    bl func_0209f21c
    cmp r0, #0x2
    addeq sp, sp, #0x4
    moveq r0, #0x1
    ldmeqia sp!, {pc}
    bl func_ov004_021fcc10
    mov r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021fc544
