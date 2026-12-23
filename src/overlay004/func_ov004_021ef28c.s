; func_ov004_021ef28c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e72c4
        .extern func_ov004_021e7958
        .extern func_ov004_021ef1e0
        .extern func_ov004_021f8be8
        .extern func_ov004_021fed24
        .global func_ov004_021ef28c
        .arm
func_ov004_021ef28c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e72c4
    mov r0, #0x15
    bl func_ov004_021f8be8
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021ef1e0
