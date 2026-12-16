; func_ov000_021b2f64 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern OS_SPrintf
        .extern data_ov000_021c7318
        .extern func_02006c0c
        .global func_ov000_021b2f64
        .arm
func_ov000_021b2f64:
    stmdb sp!, {r3, lr}
    sub sp, sp, #0x20
    ldr r1, _LIT0
    mov r2, r0
    add r0, sp, #0x0
    bl OS_SPrintf
    add r0, sp, #0x0
    mov r1, #0x4
    mov r2, #0x0
    bl func_02006c0c
    add sp, sp, #0x20
    ldmia sp!, {r3, pc}
_LIT0: .word data_ov000_021c7318
