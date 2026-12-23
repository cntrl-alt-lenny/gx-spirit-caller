; func_ov004_022007b8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_0208cc90
        .extern func_0208d1e4
        .extern func_02094504
        .global func_ov004_022007b8
        .arm
func_ov004_022007b8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    bl func_0208d1e4
    mov r0, #0x0
    mov r1, #0x6800000
    mov r2, #0x40000
    bl func_02094504
    ldr r1, _LIT1
    mov r0, #0x0
    mov r2, #0x24000
    bl func_02094504
    bl func_0208cc90
    mov r0, #0x200
    mov r1, #0x7000000
    mov r2, #0x400
    bl func_02094504
    mov r0, #0x0
    mov r1, #0x5000000
    mov r2, #0x400
    bl func_02094504
    mov r0, #0x200
    ldr r1, _LIT2
    mov r2, #0x400
    bl func_02094504
    mov r0, #0x0
    ldr r1, _LIT3
    mov r2, #0x400
    bl func_02094504
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word 0x000001f3
_LIT1: .word 0x06880000
_LIT2: .word 0x07000400
_LIT3: .word 0x05000400
