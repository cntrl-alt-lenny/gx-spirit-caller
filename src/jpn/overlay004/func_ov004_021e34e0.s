; func_ov004_021e34e0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02208d10
        .extern data_ov004_02208d20
        .extern data_ov004_02293868
        .extern func_ov004_021e32ec
        .extern func_ov004_021e3360
        .extern func_ov004_021fdf50
        .extern func_ov004_021fe548
        .extern func_ov004_021ff71c
        .extern func_ov004_02200900
        .global func_ov004_021e34e0
        .arm
func_ov004_021e34e0:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, lr}
    ldr r2, _LIT0
    mov r4, r0
    mov r0, #0x1c
    mov r1, #0x4
    ldrb r8, [r2, r4]
    bl func_ov004_021ff71c
    ldr r9, _LIT1
    mvn r1, #0x1
    str r0, [r9]
    strb r1, [r0, #0x16]
    ldr r0, [r9]
    cmp r8, #0x0
    strb r4, [r0, #0x17]
    mov r7, #0x0
    ble .L_90
    ldr r0, _LIT2
    add r6, r0, r4, lsl #0x1
    mov r5, r7
    mov r4, #0x1
    mvn sl, #0x0
.L_54:
    ldrb r1, [r6]
    mov r0, r5
    mov r2, r4
    bl func_ov004_021fe548
    ldr r2, [r9]
    mov r1, sl
    str r0, [r2, r7, lsl #0x2]
    ldr r0, [r9]
    mov r2, r4
    ldr r0, [r0, r7, lsl #0x2]
    bl func_ov004_021fdf50
    add r7, r7, #0x1
    cmp r7, r8
    add r6, r6, #0x1
    blt .L_54
.L_90:
    mov r1, #0x1
    mov r2, r1
    mov r0, #0x0
    bl func_ov004_021fe548
    ldr r3, _LIT1
    mvn r1, #0x0
    ldr r4, [r3]
    mov r2, #0x1
    str r0, [r4, #0x8]
    ldr r0, [r3]
    ldr r0, [r0, #0x8]
    bl func_ov004_021fdf50
    mov r0, #0xc0
    bl func_ov004_021e3360
    mov r0, #0x0
    ldr r1, _LIT3
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200900
    ldr r1, _LIT1
    ldr r1, [r1]
    str r0, [r1, #0xc]
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
_LIT0: .word data_ov004_02208d10
_LIT1: .word data_ov004_02293868
_LIT2: .word data_ov004_02208d20
_LIT3: .word func_ov004_021e32ec
