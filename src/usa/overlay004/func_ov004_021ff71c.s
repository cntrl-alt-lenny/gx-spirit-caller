; func_ov004_021ff71c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_02094500
        .extern func_ov004_021ff740
        .global func_ov004_021ff71c
        .arm
func_ov004_021ff71c:
    stmdb sp!, {r4, lr}
    mov r4, r0
    bl func_ov004_021ff740
    mov r2, r4
    mov r1, #0x0
    mov r4, r0
    bl func_02094500
    mov r0, r4
    ldmia sp!, {r4, pc}
