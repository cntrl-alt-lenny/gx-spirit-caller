; func_ov004_021fbdcc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_020a053c
        .global func_ov004_021fbdcc
        .arm
func_ov004_021fbdcc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r3, r1
    mov ip, #0x1e
    mov r1, #0x3
    mov r2, #0x11
    str ip, [sp]
    bl func_020a053c
    add sp, sp, #0x4
    ldmia sp!, {pc}
