; func_ov004_021e7d3c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938f0
        .extern func_ov004_021fdb14
        .extern func_ov004_021fe6b4
        .global func_ov004_021e7d3c
        .arm
func_ov004_021e7d3c:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r5, r0
    ldr r0, [r1]
    ldr r0, [r0, #0x60]
    bl func_ov004_021fe6b4
    mov r4, r0
    add r1, sp, #0x0
    mov r0, r5
    mov r2, #0x4
    bl func_ov004_021fdb14
    str r0, [r4, #0x8]
    ldr r1, [r4, #0x8]
    mov r0, r4
    add r2, r1, #0x20
    add r1, r2, #0x10
    str r1, [r4]
    ldr r1, [r2, #0x4]
    add r1, r2, r1
    add r1, r1, #0x8
    str r1, [r4, #0x4]
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_022938f0
