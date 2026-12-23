; func_ov004_021fe7f0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021fe828
        .extern func_ov004_0220035c
        .global func_ov004_021fe7f0
        .arm
func_ov004_021fe7f0:
    stmdb sp!, {r4, r5, r6, lr}
    sub sp, sp, #0x8
    mov r5, r1
    add r1, sp, #0x0
    mov r6, r0
    bl func_ov004_0220035c
    mov r4, r0
    mov r0, r6
    mov r1, r5
    mov r2, r4
    bl func_ov004_021fe828
    mov r0, r4
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, pc}
