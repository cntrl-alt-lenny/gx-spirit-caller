; func_ov004_02200874 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a8c
        .extern func_020904f4
        .extern func_0209053c
        .extern func_ov004_021fe6b4
        .extern func_ov004_021fffc4
        .global func_ov004_02200874
        .arm
func_ov004_02200874:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    ldr r4, _LIT0
    mov r7, r0
    ldr r0, [r4]
    mov r8, r1
    ldr r0, [r0, r7, lsl #0x6]
    mov r4, r2
    mov r6, r3
    bl func_ov004_021fe6b4
    mov r5, r0
    str r8, [r5, #0x8]
    str r4, [r5, #0xc]
    ldrb r1, [sp, #0x18]
    strb r6, [r5, #0x10]
    mov r0, #0x1
    strb r1, [r5, #0x11]
    bl func_020904f4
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
    bl func_ov004_021fffc4
    b .L_78
.L_70:
    ldr r0, [r0, #0x4]
    b .L_58
.L_78:
    mov r0, r4
    bl func_0209053c
    mov r0, r5
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_02293a8c
