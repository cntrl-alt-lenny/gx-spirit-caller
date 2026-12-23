; func_ov004_021fc31c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021fcc10
        .extern func_ov004_021fcc30
        .global func_ov004_021fc31c
        .arm
func_ov004_021fc31c:
    stmdb sp!, {r4, lr}
    mov r4, r0
    ldrh r0, [r4, #0x2]
    cmp r0, #0x0
    beq .L_28
    mov r0, #0x9
    bl func_ov004_021fcc30
    ldrh r0, [r4, #0x2]
    bl func_ov004_021fcc10
    ldmia sp!, {r4, pc}
.L_28:
    mov r0, #0x1
    bl func_ov004_021fcc30
    ldmia sp!, {r4, pc}
