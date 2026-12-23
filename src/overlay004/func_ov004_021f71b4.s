; func_ov004_021f71b4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c1c
        .extern func_0208fb28
        .extern func_02092904
        .global func_ov004_021f71b4
        .arm
func_ov004_021f71b4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrb r0, [r1, #0x604]
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    add r0, r1, #0x4
    mov r1, #0x600
    bl func_02092904
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    mov r2, #0x600
    add r0, r0, #0x4
    bl func_0208fb28
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    strb r1, [r0, #0x604]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c1c
