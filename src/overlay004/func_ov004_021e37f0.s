; func_ov004_021e37f0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293acc
        .extern func_ov004_021feff8
        .global func_ov004_021e37f0
        .arm
func_ov004_021e37f0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    addeq sp, sp, #0x4
    moveq r0, #0x0
    ldmeqia sp!, {pc}
    mov r0, #0x1
    bl func_ov004_021feff8
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    mov r0, #0x1
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293acc
