; func_ov004_021fe590 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021fe5c8
        .extern func_ov004_022000fc
        .global func_ov004_021fe590
        .arm
func_ov004_021fe590:
    stmdb sp!, {r4, r5, r6, lr}
    sub sp, sp, #0x8
    mov r5, r1
    add r1, sp, #0x0
    mov r6, r0
    bl func_ov004_022000fc
    mov r4, r0
    mov r0, r6
    mov r1, r5
    mov r2, r4
    bl func_ov004_021fe5c8
    mov r0, r4
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, pc}
