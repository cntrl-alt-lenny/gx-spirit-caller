; func_ov004_02200ad4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293cec
        .extern func_020905dc
        .extern func_02090624
        .extern func_ov004_021fe914
        .extern func_ov004_02200224
        .global func_ov004_02200ad4
        .arm
func_ov004_02200ad4:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    ldr r4, _LIT0
    mov r7, r0
    ldr r0, [r4]
    mov r8, r1
    ldr r0, [r0, r7, lsl #0x6]
    mov r4, r2
    mov r6, r3
    bl func_ov004_021fe914
    mov r5, r0
    str r8, [r5, #0x8]
    str r4, [r5, #0xc]
    ldrb r1, [sp, #0x18]
    strb r6, [r5, #0x10]
    mov r0, #0x1
    strb r1, [r5, #0x11]
    bl func_020905dc
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    add r0, r0, r7, lsl #0x6
    ldr r0, [r0, #0x10]
.L_58:
    ldrb r1, [r0, #0x10]
    cmp r6, r1
    bcs .L_70
    mov r1, r5
    bl func_ov004_02200224
    b .L_78
.L_70:
    ldr r0, [r0, #0x4]
    b .L_58
.L_78:
    mov r0, r4
    bl func_02090624
    mov r0, r5
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_02293cec
