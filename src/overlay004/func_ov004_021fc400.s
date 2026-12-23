; func_ov004_021fc400 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021fb954
        .extern func_ov004_021fc3bc
        .extern func_ov004_021fcc10
        .extern func_ov004_021fcc30
        .global func_ov004_021fc400
        .arm
func_ov004_021fc400:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldrh r0, [r0, #0x2]
    cmp r0, #0x0
    beq .L_24
    bl func_ov004_021fcc10
    bl func_ov004_021fb954
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_24:
    bl func_ov004_021fc3bc
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {pc}
