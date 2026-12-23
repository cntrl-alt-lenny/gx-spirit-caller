; func_ov004_021e5104 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02208db0
        .extern data_ov004_02208dbc
        .extern data_ov004_02208dc0
        .extern data_ov004_02208ddc
        .extern data_ov004_02208de4
        .extern data_ov004_02208dec
        .extern data_ov004_02208df0
        .extern data_ov004_02208df4
        .extern data_ov004_02208dfc
        .extern data_ov004_02208e00
        .extern data_ov004_02208e04
        .extern data_ov004_02208e0c
        .extern data_ov004_022097f0
        .extern data_ov004_0220a3f4
        .extern data_ov004_022938bc
        .extern func_ov004_021e4720
        .extern func_ov004_021e48d8
        .extern func_ov004_021e5094
        .extern func_ov004_021e50cc
        .extern func_ov004_021ff2b0
        .extern func_ov004_021ff918
        .global func_ov004_021e5104
        .arm
func_ov004_021e5104:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0xc
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldr r1, [r1]
    mov r2, #0x0
    strb r2, [r1, #0x11c]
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
    bl func_ov004_021e48d8
.L_a4:
    ldr r0, _LIT0
    ldr r0, [r0]
    strb r4, [r0, #0x121]
    bl func_ov004_021e4720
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
    bl func_ov004_021ff2b0
    mov r0, r5
    bl func_ov004_021ff918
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
    bl func_ov004_021e48d8
.L_140:
    ldr r0, _LIT0
    add r1, r4, #0x2f
    ldr r0, [r0]
    strb r1, [r0, #0x121]
    bl func_ov004_021e4720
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
    bl func_ov004_021ff2b0
    mov r0, r5
    bl func_ov004_021ff918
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
    bl func_ov004_021e4720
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
    bl func_ov004_021ff2b0
    add r0, sp, #0x0
    bl func_ov004_021ff918
    cmp r0, #0x0
    beq .L_24c
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x100
    ldrsb r0, [r0, #0x1e]
    cmp r0, #0x2f
    addne sp, sp, #0xc
    ldmneia sp!, {r4, r5, r6, r7, pc}
    bl func_ov004_021e50cc
    ldr r0, _LIT0
    mov r1, #0x2f
    ldr r0, [r0]
    strb r1, [r0, #0x121]
    bl func_ov004_021e4720
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_24c:
    ldr r0, _LIT13
    ldr r1, _LIT14
    add r2, sp, #0x0
    bl func_ov004_021ff2b0
    add r0, sp, #0x0
    bl func_ov004_021ff918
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
    bl func_ov004_021e5094
    ldr r0, _LIT0
    mov r1, #0x30
    ldr r0, [r0]
    strb r1, [r0, #0x121]
    bl func_ov004_021e4720
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_022938bc
_LIT1: .word data_ov004_022097f0
_LIT2: .word data_ov004_02208e0c
_LIT3: .word data_ov004_02208dc0
_LIT4: .word data_ov004_0220a3f4
_LIT5: .word data_ov004_02208e04
_LIT6: .word data_ov004_02208df4
_LIT7: .word data_ov004_02208ddc
_LIT8: .word data_ov004_02208de4
_LIT9: .word data_ov004_02208dbc
_LIT10: .word data_ov004_02208db0
_LIT11: .word data_ov004_02208dec
_LIT12: .word data_ov004_02208dfc
_LIT13: .word data_ov004_02208df0
_LIT14: .word data_ov004_02208e00
