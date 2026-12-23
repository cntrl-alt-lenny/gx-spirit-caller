; func_ov004_021e3b10 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_02092904
        .extern func_ov004_021e3b58
        .extern func_ov004_021fdd38
        .extern func_ov004_021fdd74
        .global func_ov004_021e3b10
        .arm
func_ov004_021e3b10:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r5, r1
    bl func_ov004_021e3b58
    add r1, sp, #0x0
    mov r2, #0x4
    bl func_ov004_021fdd74
    ldr r1, [sp]
    mov r4, r0
    bl func_02092904
    ldr r2, [sp]
    mov r0, r4
    mov r1, #0x0
    blx r5
    mov r0, r4
    bl func_ov004_021fdd38
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
