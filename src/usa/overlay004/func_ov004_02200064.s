; func_ov004_02200064 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021ff740
        .global func_ov004_02200064
        .arm
func_ov004_02200064:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x10
    mov r1, #0x4
    bl func_ov004_021ff740
    mov r2, #0x0
    str r2, [r0]
    add r1, r0, #0x8
    str r1, [r0, #0x4]
    str r0, [r0, #0x8]
    str r2, [r0, #0xc]
    add sp, sp, #0x4
    ldmia sp!, {pc}
