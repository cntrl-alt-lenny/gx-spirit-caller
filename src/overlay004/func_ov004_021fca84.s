; func_ov004_021fca84 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021fca10
        .extern func_ov004_021fcc10
        .extern func_ov004_021fcc30
        .global func_ov004_021fca84
        .arm
func_ov004_021fca84:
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
    bl func_ov004_021fca10
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {pc}
