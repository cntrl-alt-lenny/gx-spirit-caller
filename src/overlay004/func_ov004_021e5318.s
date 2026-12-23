; func_ov004_021e5318 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209010
        .extern data_ov004_0220901c
        .extern data_ov004_02209020
        .extern data_ov004_0220903c
        .extern data_ov004_02209044
        .extern data_ov004_0220904c
        .extern data_ov004_02209050
        .extern data_ov004_02209054
        .extern data_ov004_0220905c
        .extern data_ov004_02209060
        .extern data_ov004_02209064
        .extern data_ov004_0220906c
        .extern data_ov004_02209a50
        .extern data_ov004_0220a654
        .extern data_ov004_02293b1c
        .extern func_ov004_021e4934
        .extern func_ov004_021e4aec
        .extern func_ov004_021e52a8
        .extern func_ov004_021e52e0
        .extern func_ov004_021ff510
        .extern func_ov004_021ffb78
        .global func_ov004_021e5318
        .arm
func_ov004_021e5318:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0xc
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldr r1, [r1]
    mov r2, #0x0
    strb r2, [r1, #0x11c]
    bl func_ov004_021ffb78
    cmp r0, #0x0
    addeq sp, sp, #0xc
    ldmeqia sp!, {r4, r5, r6, r7, pc}
    ldr r7, _LIT2
    mov r4, #0x0
    ldr r6, _LIT3
    add r5, sp, #0x0
.L_3c:
    mov r0, r7
    mov r1, r6
    mov r2, r5
    bl func_ov004_021ff510
    mov r0, r5
    bl func_ov004_021ffb78
    cmp r0, #0x0
    beq .L_bc
    ldr r1, _LIT0
    ldr r3, [r1]
    add r0, r3, #0x100
    ldrsb r0, [r0, #0x1e]
    cmp r0, r4
    addne sp, sp, #0xc
    ldmneia sp!, {r4, r5, r6, r7, pc}
    ldrb r2, [r3, #0x11d]
    ldr r0, _LIT4
    ldr r0, [r0, r2, lsl #0x2]
    ldrb r0, [r0, r4]
    strb r0, [r3, #0x11c]
    ldr r0, [r1]
    ldrb r0, [r0, #0x11d]
    cmp r0, #0x1
    bne .L_a4
    mov r0, #0x0
    bl func_ov004_021e4aec
.L_a4:
    ldr r0, _LIT0
    ldr r0, [r0]
    strb r4, [r0, #0x121]
    bl func_ov004_021e4934
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_bc:
    add r4, r4, #0x1
    cmp r4, #0x2f
    add r7, r7, #0x4
    blt .L_3c
    ldr r7, _LIT5
    ldr r6, _LIT6
    mov r4, #0x2
    add r5, sp, #0x0
.L_dc:
    mov r0, r6
    mov r1, r7
    mov r2, r5
    bl func_ov004_021ff510
    mov r0, r5
    bl func_ov004_021ffb78
    cmp r0, #0x0
    beq .L_15c
    ldr r1, _LIT0
    add r2, r4, #0x2f
    ldr r3, [r1]
    add r0, r3, #0x100
    ldrsb r0, [r0, #0x1e]
    cmp r0, r2
    addne sp, sp, #0xc
    ldmneia sp!, {r4, r5, r6, r7, pc}
    ldr r0, _LIT7
    ldrb r0, [r0, r4]
    strb r0, [r3, #0x11c]
    ldr r0, [r1]
    ldrb r0, [r0, #0x11d]
    cmp r0, #0x1
    bne .L_140
    mov r0, #0x0
    bl func_ov004_021e4aec
.L_140:
    ldr r0, _LIT0
    add r1, r4, #0x2f
    ldr r0, [r0]
    strb r1, [r0, #0x121]
    bl func_ov004_021e4934
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_15c:
    add r4, r4, #0x1
    cmp r4, #0x4
    add r7, r7, #0x4
    add r6, r6, #0x4
    blt .L_dc
    ldr r7, _LIT8
    mov r4, #0x0
    ldr r6, _LIT9
    add r5, sp, #0x0
.L_180:
    mov r0, r7
    mov r1, r6
    mov r2, r5
    bl func_ov004_021ff510
    mov r0, r5
    bl func_ov004_021ffb78
    cmp r0, #0x0
    beq .L_1e0
    ldr r1, _LIT0
    add r2, r4, #0x33
    ldr r3, [r1]
    add r0, r3, #0x100
    ldrsb r0, [r0, #0x1e]
    cmp r0, r2
    addne sp, sp, #0xc
    ldmneia sp!, {r4, r5, r6, r7, pc}
    ldr r0, _LIT10
    ldrb r0, [r0, r4]
    strb r0, [r3, #0x11c]
    ldr r0, [r1]
    strb r2, [r0, #0x121]
    bl func_ov004_021e4934
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_1e0:
    add r4, r4, #0x1
    cmp r4, #0x2
    add r7, r7, #0x4
    blt .L_180
    ldr r0, _LIT11
    ldr r1, _LIT12
    add r2, sp, #0x0
    bl func_ov004_021ff510
    add r0, sp, #0x0
    bl func_ov004_021ffb78
    cmp r0, #0x0
    beq .L_24c
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x100
    ldrsb r0, [r0, #0x1e]
    cmp r0, #0x2f
    addne sp, sp, #0xc
    ldmneia sp!, {r4, r5, r6, r7, pc}
    bl func_ov004_021e52e0
    ldr r0, _LIT0
    mov r1, #0x2f
    ldr r0, [r0]
    strb r1, [r0, #0x121]
    bl func_ov004_021e4934
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_24c:
    ldr r0, _LIT13
    ldr r1, _LIT14
    add r2, sp, #0x0
    bl func_ov004_021ff510
    add r0, sp, #0x0
    bl func_ov004_021ffb78
    cmp r0, #0x0
    addeq sp, sp, #0xc
    ldmeqia sp!, {r4, r5, r6, r7, pc}
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x100
    ldrsb r0, [r0, #0x1e]
    cmp r0, #0x30
    addne sp, sp, #0xc
    ldmneia sp!, {r4, r5, r6, r7, pc}
    bl func_ov004_021e52a8
    ldr r0, _LIT0
    mov r1, #0x30
    ldr r0, [r0]
    strb r1, [r0, #0x121]
    bl func_ov004_021e4934
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_02293b1c
_LIT1: .word data_ov004_02209a50
_LIT2: .word data_ov004_0220906c
_LIT3: .word data_ov004_02209020
_LIT4: .word data_ov004_0220a654
_LIT5: .word data_ov004_02209064
_LIT6: .word data_ov004_02209054
_LIT7: .word data_ov004_0220903c
_LIT8: .word data_ov004_02209044
_LIT9: .word data_ov004_0220901c
_LIT10: .word data_ov004_02209010
_LIT11: .word data_ov004_0220904c
_LIT12: .word data_ov004_0220905c
_LIT13: .word data_ov004_02209050
_LIT14: .word data_ov004_02209060
