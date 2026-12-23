; func_ov004_021ece90 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293950
        .extern data_ov004_02293954
        .extern func_0208bcf8
        .extern func_ov004_021ecbcc
        .extern func_ov004_021ecc8c
        .extern func_ov004_021ecd18
        .extern func_ov004_021feb4c
        .extern func_ov004_021fec14
        .global func_ov004_021ece90
        .arm
func_ov004_021ece90:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x1c
    ldrh r0, [r0]
    bl func_0208bcf8
    ldr r1, _LIT1
    mov r7, r0
    ldr r0, [r1]
    mov r1, #0x0
    ldrb r6, [r0, #0x51]
    ldr r0, [r0, #0xc]
    bl func_ov004_021fec14
    cmp r6, #0x5
    movgt r6, #0x5
    mov r5, r7
    cmp r6, #0x0
    mov r4, #0x0
    ble .L_68
.L_4c:
    mov r0, r5
    mov r1, r4
    bl func_ov004_021ecd18
    add r4, r4, #0x1
    cmp r4, r6
    add r5, r5, #0x1
    blt .L_4c
.L_68:
    cmp r6, #0x0
    mov r4, #0x0
    ble .L_90
.L_74:
    mov r0, r7
    mov r1, r4
    bl func_ov004_021ecc8c
    add r4, r4, #0x1
    cmp r4, r6
    add r7, r7, #0x1
    blt .L_74
.L_90:
    ldr r0, _LIT1
    ldr r0, [r0]
    ldr r0, [r0, #0xc]
    bl func_ov004_021feb4c
    bl func_ov004_021ecbcc
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_02293950
_LIT1: .word data_ov004_02293954
