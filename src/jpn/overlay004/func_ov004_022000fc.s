; func_ov004_022000fc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern Copy32
        .extern data_ov004_02293a50
        .extern func_ov004_021fe6b4
        .global func_ov004_022000fc
        .arm
func_ov004_022000fc:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r2, _LIT0
    mov r5, r1
    ldr r1, [r2]
    add r0, r1, r0, lsl #0x2
    ldr r0, [r0, #0x800]
    bl func_ov004_021fe6b4
    mov r4, r0
    mov r0, r5
    mov r1, r4
    mov r2, #0x8
    bl Copy32
    mov r0, r4
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293a50
