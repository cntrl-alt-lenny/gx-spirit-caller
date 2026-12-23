; func_ov004_021fc0bc - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021fc9b0
        .extern func_ov004_021fc9d0
        .global func_ov004_021fc0bc
        .arm
func_ov004_021fc0bc:
    stmdb sp!, {r4, lr}
    mov r4, r0
    ldrh r0, [r4, #0x2]
    cmp r0, #0x0
    beq .L_28
    mov r0, #0x9
    bl func_ov004_021fc9d0
    ldrh r0, [r4, #0x2]
    bl func_ov004_021fc9b0
    ldmia sp!, {r4, pc}
.L_28:
    mov r0, #0x1
    bl func_ov004_021fc9d0
    ldmia sp!, {r4, pc}
