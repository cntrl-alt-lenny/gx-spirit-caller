; func_ov004_021ebd9c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e3690
        .extern func_ov004_021ebf94
        .extern func_ov004_021ffd70
        .global func_ov004_021ebd9c
        .arm
func_ov004_021ebd9c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x2
    bl func_ov004_021ffd70
    cmp r0, #0x0
    beq .L_28
    mov r0, #0x0
    bl func_ov004_021e3690
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_28:
    bl func_ov004_021ebf94
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021e3690
    add sp, sp, #0x4
    ldmia sp!, {pc}
