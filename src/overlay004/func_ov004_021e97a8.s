; func_ov004_021e97a8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e36c4
        .extern func_ov004_021e7958
        .extern func_ov004_021e9724
        .extern func_ov004_021fec44
        .extern func_ov004_021fed24
        .global func_ov004_021e97a8
        .arm
func_ov004_021e97a8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e36c4
    mov r1, #0x1
    mov r2, r1
    mov r0, #0x3
    mov r3, #0x8
    bl func_ov004_021fec44
    mov r0, #0x3
    mov r1, #0x0
    mov r2, #0x15
    mov r3, #0x8
    bl func_ov004_021fec44
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021e9724
