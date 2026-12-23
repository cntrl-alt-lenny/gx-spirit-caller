; func_ov004_021e99f4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021e3620
        .extern func_ov004_021e3c54
        .extern func_ov004_021e7744
        .extern func_ov004_021e9718
        .extern func_ov004_021e9774
        .extern func_ov004_021e9958
        .global func_ov004_021e99f4
        .arm
func_ov004_021e99f4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e9958
    mov r0, #0x11
    bl func_ov004_021e3c54
    mov r0, #0x3a
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3620
    bl func_ov004_021e9774
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021e9718
