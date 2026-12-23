; func_ov004_02200000 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_020904f4
        .extern func_0209053c
        .global func_ov004_02200000
        .arm
func_ov004_02200000:
    stmdb sp!, {r4, lr}
    mov r4, r0
    mov r0, #0x1
    bl func_020904f4
    ldr r3, [r4, #0x4]
    ldr r2, [r4]
    mov r1, #0x0
    str r3, [r2, #0x4]
    ldr r3, [r4]
    ldr r2, [r4, #0x4]
    str r3, [r2]
    str r1, [r4, #0x4]
    ldr r1, [r4, #0x4]
    str r1, [r4]
    bl func_0209053c
    ldmia sp!, {r4, pc}
