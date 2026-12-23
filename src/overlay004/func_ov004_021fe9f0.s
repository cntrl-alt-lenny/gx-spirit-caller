; func_ov004_021fe9f0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021fea30
        .global func_ov004_021fe9f0
        .arm
func_ov004_021fe9f0:
    stmdb sp!, {r4, r5, r6, lr}
    mov r6, r0
    mov r5, r1
    mov r4, r2
    bl func_ov004_021fea30
    cmp r6, #0x0
    mov r2, #0x0
    ble .L_38
.L_20:
    add r1, r0, r2, lsl #0x2
    add r2, r2, #0x1
    str r5, [r1, #0x4]
    cmp r2, r6
    add r5, r5, r4
    blt .L_20
.L_38:
    strb r6, [r0, #0x3]
    ldmia sp!, {r4, r5, r6, pc}
