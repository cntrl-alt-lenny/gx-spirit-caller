; func_ov004_02200170 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a50
        .extern func_0208fd08
        .extern func_0208fd70
        .extern func_0209281c
        .global func_ov004_02200170
        .arm
func_ov004_02200170:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x800
    ldr r0, [r0]
    bl func_0209281c
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    mov r2, #0x400
    bl func_0208fd70
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    mov r2, #0x400
    add r0, r0, #0x400
    bl func_0208fd08
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a50
