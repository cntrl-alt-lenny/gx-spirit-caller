; func_ov004_021f6d68 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c18
        .extern func_ov004_021e36c4
        .extern func_ov004_021e7958
        .extern func_ov004_021f6c58
        .extern func_ov004_021fec44
        .extern func_ov004_021fed24
        .global func_ov004_021f6d68
        .arm
func_ov004_021f6d68:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e36c4
    ldr r0, _LIT0
    ldrb r0, [r0]
    add r0, r0, #0xfe
    and r0, r0, #0xff
    cmp r0, #0x1
    bhi .L_4c
    mov r1, #0x1
    mov r2, r1
    mov r0, #0x3
    mov r3, #0x8
    bl func_ov004_021fec44
.L_4c:
    mov r0, #0x3
    mov r1, #0x0
    mov r2, #0x15
    mov r3, #0x8
    bl func_ov004_021fec44
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c18
_LIT1: .word func_ov004_021f6c58
