; func_ov004_021fb86c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0220b090
        .extern data_ov004_0220b0c0
        .extern data_ov004_02293a04
        .extern data_ov004_02293a08
        .extern func_0209feb4
        .extern func_ov004_021fc9b0
        .global func_ov004_021fb86c
        .arm
func_ov004_021fb86c:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    ldr r2, _LIT1
    ldr r3, [r1]
    mov r1, r0
    add r0, r3, r2
    add r2, r3, #0x1c00
    bl func_0209feb4
    mov r4, r0
    cmp r4, #0x7
    bne .L_50
    ldr r0, _LIT2
    ldr r2, [r0]
    cmp r2, #0x0
    beq .L_48
    ldr r1, _LIT3
    mov r0, #0x8000000
    blx r2
.L_48:
    mov r0, #0x0
    ldmia sp!, {r4, pc}
.L_50:
    cmp r4, #0x5
    bne .L_84
    ldr r0, _LIT2
    ldr r2, [r0]
    cmp r2, #0x0
    beq .L_74
    ldr r1, _LIT4
    mov r0, #0x8000000
    blx r2
.L_74:
    mov r0, r4
    bl func_ov004_021fc9b0
    mov r0, #0x0
    ldmia sp!, {r4, pc}
.L_84:
    cmp r4, #0x0
    moveq r0, #0x1
    ldmeqia sp!, {r4, pc}
    bl func_ov004_021fc9b0
    mov r0, #0x0
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293a08
_LIT1: .word 0x000013e0
_LIT2: .word data_ov004_02293a04
_LIT3: .word data_ov004_0220b090
_LIT4: .word data_ov004_0220b0c0
