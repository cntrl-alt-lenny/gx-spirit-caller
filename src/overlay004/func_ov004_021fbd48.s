; func_ov004_021fbd48 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_0209e8d0
        .extern func_ov004_021fbe00
        .extern func_ov004_021fcc10
        .extern func_ov004_021fcc30
        .global func_ov004_021fbd48
        .arm
func_ov004_021fbd48:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldrh r0, [r0, #0x2]
    cmp r0, #0x0
    beq .L_28
    bl func_ov004_021fcc10
    mov r0, #0xa
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_28:
    ldr r0, _LIT0
    bl func_0209e8d0
    cmp r0, #0x0
    beq .L_4c
    bl func_ov004_021fcc10
    mov r0, #0xa
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_4c:
    mov r0, #0x1
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021fbe00
