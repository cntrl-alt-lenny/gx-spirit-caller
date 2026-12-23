; func_ov004_021eb920 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e7958
        .extern func_ov004_021eb8f0
        .extern func_ov004_021fa898
        .extern func_ov004_021fed24
        .global func_ov004_021eb920
        .arm
func_ov004_021eb920:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x0
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r2, #0x0
    mov r0, #0x1d
    mov r1, #0x4
    mvn r3, #0x0
    str r2, [sp]
    bl func_ov004_021fa898
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021eb8f0
