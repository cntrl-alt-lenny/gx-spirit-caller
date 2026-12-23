; func_ov004_021ffeac - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_027e0000
        .extern func_ov004_0220091c
        .global func_ov004_021ffeac
        .arm
func_ov004_021ffeac:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_0220091c
    ldr r0, _LIT0
    add r0, r0, #0x3000
    ldr r1, [r0, #0xff8]
    orr r1, r1, #0x1
    str r1, [r0, #0xff8]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_027e0000
