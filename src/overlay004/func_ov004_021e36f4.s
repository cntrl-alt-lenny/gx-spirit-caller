; func_ov004_021e36f4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02208f70
        .extern data_ov004_02208f80
        .extern data_ov004_02293ac8
        .extern func_ov004_021e3500
        .extern func_ov004_021e3574
        .extern func_ov004_021fe1b0
        .extern func_ov004_021fe7a8
        .extern func_ov004_021ff97c
        .extern func_ov004_02200b60
        .global func_ov004_021e36f4
        .arm
func_ov004_021e36f4:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, lr}
    ldr r2, _LIT0
    mov r4, r0
    mov r0, #0x1c
    mov r1, #0x4
    ldrb r8, [r2, r4]
    bl func_ov004_021ff97c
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
    bl func_ov004_021fe7a8
    ldr r2, [r9]
    mov r1, sl
    str r0, [r2, r7, lsl #0x2]
    ldr r0, [r9]
    mov r2, r4
    ldr r0, [r0, r7, lsl #0x2]
    bl func_ov004_021fe1b0
    add r7, r7, #0x1
    cmp r7, r8
    add r6, r6, #0x1
    blt .L_54
.L_90:
    mov r1, #0x1
    mov r2, r1
    mov r0, #0x0
    bl func_ov004_021fe7a8
    ldr r3, _LIT1
    mvn r1, #0x0
    ldr r4, [r3]
    mov r2, #0x1
    str r0, [r4, #0x8]
    ldr r0, [r3]
    ldr r0, [r0, #0x8]
    bl func_ov004_021fe1b0
    mov r0, #0xc0
    bl func_ov004_021e3574
    mov r0, #0x0
    ldr r1, _LIT3
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200b60
    ldr r1, _LIT1
    ldr r1, [r1]
    str r0, [r1, #0xc]
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
_LIT0: .word data_ov004_02208f70
_LIT1: .word data_ov004_02293ac8
_LIT2: .word data_ov004_02208f80
_LIT3: .word func_ov004_021e3500
