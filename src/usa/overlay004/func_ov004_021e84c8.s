; func_ov004_021e84c8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e76a4
        .extern func_ov004_021e7730
        .extern func_ov004_021e7744
        .extern func_ov004_021e8d3c
        .extern func_ov004_021f4e50
        .extern func_ov004_021feac4
        .global func_ov004_021e84c8
        .arm
func_ov004_021e84c8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e76a4
    cmp r0, #0x0
    beq .L_4c
    cmp r0, #0x1
    beq .L_68
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_4c:
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7730
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_68:
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021e7730
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021e8d3c
_LIT1: .word func_ov004_021f4e50
