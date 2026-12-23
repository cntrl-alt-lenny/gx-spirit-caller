; func_ov004_021ff97c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_020945f4
        .extern func_ov004_021ff9a0
        .global func_ov004_021ff97c
        .arm
func_ov004_021ff97c:
    stmdb sp!, {r4, lr}
    mov r4, r0
    bl func_ov004_021ff9a0
    mov r2, r4
    mov r1, #0x0
    mov r4, r0
    bl func_020945f4
    mov r0, r4
    ldmia sp!, {r4, pc}
