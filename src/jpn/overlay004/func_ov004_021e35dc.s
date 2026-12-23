; func_ov004_021e35dc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0229386c
        .extern func_ov004_021fed98
        .global func_ov004_021e35dc
        .arm
func_ov004_021e35dc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    addeq sp, sp, #0x4
    moveq r0, #0x0
    ldmeqia sp!, {pc}
    mov r0, #0x1
    bl func_ov004_021fed98
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    mov r0, #0x1
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0229386c
