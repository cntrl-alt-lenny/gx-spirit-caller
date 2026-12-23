; func_ov004_021fbae8 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_0209e7dc
        .extern func_ov004_021fbba0
        .extern func_ov004_021fc9b0
        .extern func_ov004_021fc9d0
        .global func_ov004_021fbae8
        .arm
func_ov004_021fbae8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldrh r0, [r0, #0x2]
    cmp r0, #0x0
    beq .L_28
    bl func_ov004_021fc9b0
    mov r0, #0xa
    bl func_ov004_021fc9d0
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_28:
    ldr r0, _LIT0
    bl func_0209e7dc
    cmp r0, #0x0
    beq .L_4c
    bl func_ov004_021fc9b0
    mov r0, #0xa
    bl func_ov004_021fc9d0
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_4c:
    mov r0, #0x1
    bl func_ov004_021fc9d0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021fbba0
