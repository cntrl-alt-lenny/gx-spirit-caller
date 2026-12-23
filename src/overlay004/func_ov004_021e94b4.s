; func_ov004_021e94b4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e7958
        .extern func_ov004_021e9470
        .extern func_ov004_021fec44
        .extern func_ov004_021fed24
        .global func_ov004_021e94b4
        .arm
func_ov004_021e94b4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x3
    mov r1, #0x1
    mov r2, #0x3f
    mov r3, #0x40
    bl func_ov004_021fec44
    mov r0, #0x3
    mov r1, #0x0
    mov r2, #0x3f
    mov r3, #0x40
    bl func_ov004_021fec44
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021e9470
