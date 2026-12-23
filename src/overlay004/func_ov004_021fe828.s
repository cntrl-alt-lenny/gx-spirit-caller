; func_ov004_021fe828 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern Copy32
        .extern Fill32
        .extern data_ov004_02293c78
        .extern func_020944a4
        .global func_ov004_021fe828
        .arm
func_ov004_021fe828:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, lr}
    sub sp, sp, #0x8
    ldr r3, _LIT0
    mov r5, r2
    ldr r6, [r3, r0, lsl #0x2]
    mov r2, r1, lsl #0x3
    add r0, r6, r1, lsl #0x3
    ldr r3, [r0, #0x4]
    ldrh r4, [r6, r2]
    add r1, sp, #0x0
    mov r0, #0x0
    mov r2, #0x8
    add sl, r6, r3
    bl Fill32
    cmp r4, #0x0
    mov r9, #0x0
    addle sp, sp, #0x8
    ldmleia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
    add r8, sp, #0x0
    mov r7, #0x6
    mov r6, #0x8
.L_54:
    mov r0, sl
    mov r1, r8
    mov r2, r7
    bl func_020944a4
    mov r0, r8
    mov r1, r5
    mov r2, r6
    bl Copy32
    add r9, r9, #0x1
    cmp r9, r4
    add sl, sl, #0x6
    add r5, r5, #0x8
    blt .L_54
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
_LIT0: .word data_ov004_02293c78
