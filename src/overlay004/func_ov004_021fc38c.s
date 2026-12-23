; func_ov004_021fc38c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021fcc10
        .extern func_ov004_021fcc30
        .global func_ov004_021fc38c
        .arm
func_ov004_021fc38c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldrh r0, [r0, #0x2]
    cmp r0, #0x0
    beq .L_20
    bl func_ov004_021fcc10
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_20:
    mov r0, #0x1
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {pc}
