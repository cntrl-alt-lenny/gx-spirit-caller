; func_ov004_021fc088 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021fc9d0
        .global func_ov004_021fc088
        .arm
func_ov004_021fc088:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldrh r0, [r0, #0x2]
    cmp r0, #0x0
    beq .L_24
    mov r0, #0xa
    bl func_ov004_021fc9d0
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_24:
    mov r0, #0x0
    bl func_ov004_021fc9d0
    add sp, sp, #0x4
    ldmia sp!, {pc}
