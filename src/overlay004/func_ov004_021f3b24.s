; func_ov004_021f3b24 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e3a88
        .extern func_ov004_021e7958
        .extern func_ov004_021e85a8
        .extern func_ov004_021f3af0
        .extern func_ov004_021fed24
        .global func_ov004_021f3b24
        .arm
func_ov004_021f3b24:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e85a8
    mov r0, #0x1
    bl func_ov004_021e3a88
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f3af0
