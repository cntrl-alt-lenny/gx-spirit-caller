; func_ov004_021e86dc - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e78b8
        .extern func_ov004_021e7944
        .extern func_ov004_021e7958
        .extern func_ov004_021e8f50
        .extern func_ov004_021f50b0
        .extern func_ov004_021fed24
        .global func_ov004_021e86dc
        .arm
func_ov004_021e86dc:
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
    bl func_ov004_021e78b8
    cmp r0, #0x0
    beq .L_4c
    cmp r0, #0x1
    beq .L_68
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_4c:
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_68:
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021e7944
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021e8f50
_LIT1: .word func_ov004_021f50b0
