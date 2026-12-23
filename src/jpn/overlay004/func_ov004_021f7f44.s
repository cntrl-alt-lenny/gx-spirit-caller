; func_ov004_021f7f44 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939d0
        .extern func_02043a28
        .extern func_02044e9c
        .extern func_02094398
        .extern func_02094688
        .extern func_ov004_021f7dd4
        .global func_ov004_021f7f44
        .arm
func_ov004_021f7f44:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x18
    ldr r1, _LIT0
    mov r0, #0x0
    ldr r1, [r1]
    mov r2, #0x400
    bl func_02094398
    mov r3, #0x0
    ldr r0, _LIT0
    mov r2, #0xff
.L_28:
    ldr r1, [r0]
    add r1, r1, r3, lsl #0x8
    add r3, r3, #0x1
    strb r2, [r1, #0xe7]
    cmp r3, #0x3
    blt .L_28
    add r0, sp, #0x0
    bl func_02044e9c
    add r0, sp, #0x0
    bl func_02043a28
    mov r6, #0x0
    ldr r4, _LIT0
    mov r8, r0
    mov r7, r6
    mov r5, #0xe
.L_64:
    ldr r1, [r4]
    mov r0, r8
    add r1, r1, r7
    mov r2, r5
    add r1, r1, #0xf0
    bl func_02094688
    add r6, r6, #0x1
    cmp r6, #0x2
    add r7, r7, #0x100
    blt .L_64
    mov r4, #0x0
.L_90:
    mov r0, r4
    bl func_ov004_021f7dd4
    add r4, r4, #0x1
    cmp r4, #0x4
    blt .L_90
    add sp, sp, #0x18
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_022939d0
