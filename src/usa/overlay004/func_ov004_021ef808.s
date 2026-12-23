; func_ov004_021ef808 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e343c
        .extern func_ov004_021e35dc
        .extern func_ov004_021e76cc
        .extern func_ov004_021e76f4
        .extern func_ov004_021e7730
        .extern func_ov004_021e7744
        .extern func_ov004_021eff30
        .extern func_ov004_021f2488
        .extern func_ov004_021f4e50
        .extern func_ov004_021feac4
        .extern func_ov004_021fed98
        .extern func_ov004_021ff5d4
        .global func_ov004_021ef808
        .arm
func_ov004_021ef808:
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
    bl func_ov004_021e343c
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021fed98
    bl func_ov004_021e35dc
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff5d4
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff5d4
    add r1, sp, #0x0
    mov r0, #0x0
    bl func_ov004_021e76cc
    ldr r0, [sp]
    cmp r0, #0x0
    beq .L_98
    mov r0, #0x2
    mov r1, #0x1
    bl func_ov004_021e7730
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_98:
    mov r0, #0x2
    mov r1, #0x0
    bl func_ov004_021e7730
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e76f4
    mov r0, #0x0
    bl func_ov004_021eff30
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f4e50
_LIT1: .word func_ov004_021f2488
