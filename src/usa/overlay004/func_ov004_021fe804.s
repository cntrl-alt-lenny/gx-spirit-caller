; func_ov004_021fe804 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_0220084c
        .global func_ov004_021fe804
        .arm
func_ov004_021fe804:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldrsh r2, [r1, #0x4]
    add r2, r2, #0x1
    strh r2, [r1, #0x4]
    ldrsh r3, [r1, #0x4]
    ldrh r2, [r1, #0x6]
    cmp r3, r2
    addlt sp, sp, #0x4
    ldmltia sp!, {pc}
    mov r2, #0x0
    strb r2, [r1, #0x9]
    mov r1, r0
    mov r0, #0x1
    bl func_ov004_0220084c
    add sp, sp, #0x4
    ldmia sp!, {pc}
