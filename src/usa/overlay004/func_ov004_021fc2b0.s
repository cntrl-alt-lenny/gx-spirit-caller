; func_ov004_021fc2b0 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_0209ecd4
        .extern func_ov004_021fc280
        .extern func_ov004_021fc9b0
        .global func_ov004_021fc2b0
        .arm
func_ov004_021fc2b0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    bl func_0209ecd4
    cmp r0, #0x2
    addeq sp, sp, #0x4
    moveq r0, #0x1
    ldmeqia sp!, {pc}
    bl func_ov004_021fc9b0
    mov r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021fc280
