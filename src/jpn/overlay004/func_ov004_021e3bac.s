; func_ov004_021e3bac - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938b0
        .extern func_ov004_021ff71c
        .global func_ov004_021e3bac
        .arm
func_ov004_021e3bac:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x10
    mov r1, #0x4
    bl func_ov004_021ff71c
    ldr r1, _LIT0
    str r0, [r1]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022938b0
