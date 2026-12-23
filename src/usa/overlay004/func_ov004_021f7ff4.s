; func_ov004_021f7ff4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939d0
        .extern func_02094500
        .extern func_ov004_021f7dd4
        .global func_ov004_021f7ff4
        .arm
func_ov004_021f7ff4:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r5, r0
    ldr r0, [r1]
    mov r1, #0x0
    add r4, r0, r5, lsl #0x8
    mov r0, r4
    mov r2, #0xef
    bl func_02094500
    mov r1, #0xff
    mov r0, r5
    strb r1, [r4, #0xe7]
    bl func_ov004_021f7dd4
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_022939d0
