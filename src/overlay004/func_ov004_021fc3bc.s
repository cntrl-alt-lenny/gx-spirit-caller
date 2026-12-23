; func_ov004_021fc3bc - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_0209e91c
        .extern func_ov004_021fbaa4
        .extern func_ov004_021fc38c
        .extern func_ov004_021fcc10
        .extern func_ov004_021fcc30
        .global func_ov004_021fc3bc
        .arm
func_ov004_021fc3bc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x3
    bl func_ov004_021fcc30
    ldr r0, _LIT0
    mov r1, #0x0
    bl func_0209e91c
    cmp r0, #0x2
    addeq sp, sp, #0x4
    moveq r0, #0x1
    ldmeqia sp!, {pc}
    bl func_ov004_021fcc10
    bl func_ov004_021fbaa4
    mov r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021fc38c
