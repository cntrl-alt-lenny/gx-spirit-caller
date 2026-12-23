; func_ov004_021e6984 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02209080
        .extern data_ov004_02209084
        .extern data_ov004_02209088
        .extern data_ov004_02209090
        .extern data_ov004_02209094
        .extern data_ov004_022090b8
        .extern data_ov004_022090c0
        .extern data_ov004_022090c8
        .extern data_ov004_022090f0
        .extern data_ov004_022097f0
        .extern data_ov004_022938c0
        .extern func_ov004_021e618c
        .extern func_ov004_021ff2b0
        .extern func_ov004_021ff918
        .global func_ov004_021e6984
        .arm
func_ov004_021e6984:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0xc
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldr r1, [r1]
    mov r2, #0x0
    strb r2, [r1, #0x60]
    bl func_ov004_021ff918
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
    bl func_ov004_021ff2b0
    mov r0, r5
    bl func_ov004_021ff918
    cmp r0, #0x0
    beq .L_94
    ldr r0, _LIT0
    ldr r2, [r0]
    ldrsb r1, [r2, #0x61]
    cmp r1, r4
    addne sp, sp, #0xc
    ldmneia sp!, {r4, r5, r6, r7, pc}
    ldr r1, _LIT4
    ldrb r1, [r1, r4]
    strb r1, [r2, #0x60]
    ldr r0, [r0]
    strb r4, [r0, #0x63]
    bl func_ov004_021e618c
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_94:
    add r4, r4, #0x1
    cmp r4, #0xa
    add r7, r7, #0x4
    blt .L_3c
    ldr r7, _LIT5
    mov r4, #0x0
    ldr r6, _LIT6
    add r5, sp, #0x0
.L_b4:
    mov r0, r7
    mov r1, r6
    mov r2, r5
    bl func_ov004_021ff2b0
    mov r0, r5
    bl func_ov004_021ff918
    cmp r0, #0x0
    beq .L_110
    ldr r0, _LIT0
    add r2, r4, #0xa
    ldr r3, [r0]
    ldrsb r1, [r3, #0x61]
    cmp r1, r2
    addne sp, sp, #0xc
    ldmneia sp!, {r4, r5, r6, r7, pc}
    ldr r1, _LIT7
    ldrb r1, [r1, r4]
    strb r1, [r3, #0x60]
    ldr r0, [r0]
    strb r2, [r0, #0x63]
    bl func_ov004_021e618c
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_110:
    add r4, r4, #0x1
    cmp r4, #0x2
    add r7, r7, #0x4
    blt .L_b4
    ldr r7, _LIT8
    mov r4, #0x0
    ldr r6, _LIT9
    add r5, sp, #0x0
.L_130:
    mov r0, r7
    mov r1, r6
    mov r2, r5
    bl func_ov004_021ff2b0
    mov r0, r5
    bl func_ov004_021ff918
    cmp r0, #0x0
    beq .L_18c
    ldr r0, _LIT0
    add r2, r4, #0xc
    ldr r3, [r0]
    ldrsb r1, [r3, #0x61]
    cmp r1, r2
    addne sp, sp, #0xc
    ldmneia sp!, {r4, r5, r6, r7, pc}
    ldr r1, _LIT10
    ldrb r1, [r1, r4]
    strb r1, [r3, #0x60]
    ldr r0, [r0]
    strb r2, [r0, #0x63]
    bl func_ov004_021e618c
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_18c:
    add r4, r4, #0x1
    cmp r4, #0x2
    add r7, r7, #0x4
    blt .L_130
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_022938c0
_LIT1: .word data_ov004_022097f0
_LIT2: .word data_ov004_022090f0
_LIT3: .word data_ov004_02209088
_LIT4: .word data_ov004_022090c8
_LIT5: .word data_ov004_022090b8
_LIT6: .word data_ov004_02209090
_LIT7: .word data_ov004_02209084
_LIT8: .word data_ov004_022090c0
_LIT9: .word data_ov004_02209094
_LIT10: .word data_ov004_02209080
