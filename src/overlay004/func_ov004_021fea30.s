; func_ov004_021fea30 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021ff9a0
        .global func_ov004_021fea30
        .arm
func_ov004_021fea30:
    stmdb sp!, {r4, lr}
    mov r4, r0
    add r0, r4, #0x1
    mov r0, r0, lsl #0x2
    add r0, r0, #0x8
    mov r1, #0x4
    bl func_ov004_021ff9a0
    add r1, r4, #0x1
    strh r1, [r0]
    mov r1, #0x0
    strb r1, [r0, #0x2]
    strb r1, [r0, #0x3]
    ldmia sp!, {r4, pc}
