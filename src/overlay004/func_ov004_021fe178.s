; func_ov004_021fe178 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .global func_ov004_021fe178
        .arm
func_ov004_021fe178:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr lr, [r0, #0x8]
    ldr r0, _LIT0
    ldr ip, [lr, r1, lsl #0x3]
    and r0, ip, r0
    mov r0, r0, lsr #0x10
    str r0, [r2]
    ldr r0, [lr, r1, lsl #0x3]
    and r0, r0, #0xff
    str r0, [r3]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word 0x01ff0000
