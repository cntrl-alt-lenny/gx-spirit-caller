; func_ov004_021e9c08 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e3834
        .extern func_ov004_021e3e68
        .extern func_ov004_021e7958
        .extern func_ov004_021e992c
        .extern func_ov004_021e9988
        .extern func_ov004_021e9b6c
        .global func_ov004_021e9c08
        .arm
func_ov004_021e9c08:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e9b6c
    mov r0, #0x11
    bl func_ov004_021e3e68
    mov r0, #0x3a
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3834
    bl func_ov004_021e9988
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021e992c
