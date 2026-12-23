; func_ov004_021e48d8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02208e0c
        .extern data_ov004_022938bc
        .extern func_ov004_021e47fc
        .extern func_ov004_021e4964
        .global func_ov004_021e48d8
        .arm
func_ov004_021e48d8:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r6, #0x0
    ldr r1, [r1]
    mov r8, r0
    mov r5, r6
    mov r7, r6
    mov r4, r6
    strb r8, [r1, #0x11d]
    ldr r9, _LIT1
.L_2c:
    add r0, r9, r4, lsl #0x2
    ldrh r2, [r0, #0x2]
    mov r0, r8
    mov r1, r7
    bl func_ov004_021e4964
    add r7, r7, #0x1
    cmp r7, #0x4
    add r4, r4, #0xc
    blt .L_2c
    cmp r8, #0x2
    moveq r6, #0x1
    beq .L_64
    cmp r8, #0x1
    moveq r5, #0x1
.L_64:
    mov r1, r6
    mov r0, #0x2f
    bl func_ov004_021e47fc
    mov r1, r5
    mov r0, #0x30
    bl func_ov004_021e47fc
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, r8, r9, pc}
_LIT0: .word data_ov004_022938bc
_LIT1: .word data_ov004_02208e0c
