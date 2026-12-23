; func_ov004_021fe7d0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021ff740
        .global func_ov004_021fe7d0
        .arm
func_ov004_021fe7d0:
    stmdb sp!, {r4, lr}
    mov r4, r0
    add r0, r4, #0x1
    mov r0, r0, lsl #0x2
    add r0, r0, #0x8
    mov r1, #0x4
    bl func_ov004_021ff740
    add r1, r4, #0x1
    strh r1, [r0]
    mov r1, #0x0
    strb r1, [r0, #0x2]
    strb r1, [r0, #0x3]
    ldmia sp!, {r4, pc}
