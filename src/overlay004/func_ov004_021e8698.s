; func_ov004_021e8698 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e7958
        .extern func_ov004_021e8614
        .extern func_ov004_021fec44
        .global func_ov004_021e8698
        .arm
func_ov004_021e8698:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x3
    mov r1, #0x1
    mov r2, #0x3f
    mov r3, #0x14
    bl func_ov004_021fec44
    mov r0, #0x3
    mov r1, #0x0
    mov r2, #0x3f
    mov r3, #0x14
    bl func_ov004_021fec44
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021e8614
