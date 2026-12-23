; func_ov004_021fc02c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_020a0630
        .global func_ov004_021fc02c
        .arm
func_ov004_021fc02c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r3, r1
    mov ip, #0x1e
    mov r1, #0x3
    mov r2, #0x11
    str ip, [sp]
    bl func_020a0630
    add sp, sp, #0x4
    ldmia sp!, {pc}
