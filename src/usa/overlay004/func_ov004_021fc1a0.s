; func_ov004_021fc1a0 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021fb6f4
        .extern func_ov004_021fc15c
        .extern func_ov004_021fc9b0
        .extern func_ov004_021fc9d0
        .global func_ov004_021fc1a0
        .arm
func_ov004_021fc1a0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldrh r0, [r0, #0x2]
    cmp r0, #0x0
    beq .L_24
    bl func_ov004_021fc9b0
    bl func_ov004_021fb6f4
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_24:
    bl func_ov004_021fc15c
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021fc9d0
    add sp, sp, #0x4
    ldmia sp!, {pc}
