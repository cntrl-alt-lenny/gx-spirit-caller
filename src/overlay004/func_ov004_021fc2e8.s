; func_ov004_021fc2e8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021fcc30
        .global func_ov004_021fc2e8
        .arm
func_ov004_021fc2e8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldrh r0, [r0, #0x2]
    cmp r0, #0x0
    beq .L_24
    mov r0, #0xa
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_24:
    mov r0, #0x0
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {pc}
