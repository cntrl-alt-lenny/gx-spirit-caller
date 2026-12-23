; func_ov004_021e3a88 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e36f4
        .extern func_ov004_021e791c
        .global func_ov004_021e3a88
        .arm
func_ov004_021e3a88:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    mov r4, r0
    add r1, sp, #0x0
    mov r0, #0x0
    bl func_ov004_021e791c
    ldr r0, [sp]
    cmp r0, #0x1
    addne sp, sp, #0x8
    ldmneia sp!, {r4, pc}
    mov r0, r4
    bl func_ov004_021e36f4
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
