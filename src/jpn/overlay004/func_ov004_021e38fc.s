; func_ov004_021e38fc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_0209281c
        .extern func_ov004_021e3944
        .extern func_ov004_021fdad8
        .extern func_ov004_021fdb14
        .global func_ov004_021e38fc
        .arm
func_ov004_021e38fc:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r5, r1
    bl func_ov004_021e3944
    add r1, sp, #0x0
    mov r2, #0x4
    bl func_ov004_021fdb14
    ldr r1, [sp]
    mov r4, r0
    bl func_0209281c
    ldr r2, [sp]
    mov r0, r4
    mov r1, #0x0
    blx r5
    mov r0, r4
    bl func_ov004_021fdad8
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
