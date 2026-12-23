; func_ov004_022003d0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293cb0
        .extern func_0208fdf0
        .extern func_0208fe58
        .extern func_02092904
        .global func_ov004_022003d0
        .arm
func_ov004_022003d0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x800
    ldr r0, [r0]
    bl func_02092904
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    mov r2, #0x400
    bl func_0208fe58
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    mov r2, #0x400
    add r0, r0, #0x400
    bl func_0208fdf0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293cb0
