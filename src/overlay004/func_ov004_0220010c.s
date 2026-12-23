; func_ov004_0220010c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_027e0000
        .extern func_ov004_02200b7c
        .global func_ov004_0220010c
        .arm
func_ov004_0220010c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_02200b7c
    ldr r0, _LIT0
    add r0, r0, #0x3000
    ldr r1, [r0, #0xff8]
    orr r1, r1, #0x1
    str r1, [r0, #0xff8]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_027e0000
