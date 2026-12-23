; func_ov004_021e7db4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938f0
        .extern func_ov004_021fe790
        .extern func_ov004_021ff740
        .global func_ov004_021e7db4
        .arm
func_ov004_021e7db4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x64
    mov r1, #0x4
    bl func_ov004_021ff740
    mov r1, r0
    ldr r3, _LIT0
    mov r0, #0x8
    mov r2, #0xc
    str r1, [r3]
    bl func_ov004_021fe790
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x60]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022938f0
