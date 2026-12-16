; func_ov000_021b1ab4 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_ov000_021aed8c
        .extern func_ov000_021afd10
        .extern func_ov000_021b13e4
        .extern func_ov000_021b1414
        .extern func_ov000_021b142c
        .extern func_ov000_021b1444
        .extern func_ov000_021b1930
        .extern func_ov000_021b23b0
        .extern func_ov000_021b2db4
        .global func_ov000_021b1ab4
        .arm
func_ov000_021b1ab4:
    stmdb sp!, {r3, lr}
    bl func_ov000_021b13e4
    cmp r0, #0x0
    beq .L_2c
    bl func_ov000_021b1414
    cmp r0, #0x0
    bne .L_2c
    bl func_ov000_021b142c
    cmp r0, #0x0
    bne .L_2c
    bl func_ov000_021b1444
.L_2c:
    bl func_ov000_021aed8c
    bl func_ov000_021b23b0
    bl func_ov000_021afd10
    bl func_ov000_021b2db4
    bl func_ov000_021b1930
    ldmia sp!, {r3, pc}
