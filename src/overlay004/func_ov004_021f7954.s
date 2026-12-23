; func_ov004_021f7954 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209880
        .extern data_ov004_02293c28
        .extern func_ov004_021f76f4
        .extern func_ov004_021fe1b0
        .extern func_ov004_021fe224
        .extern func_ov004_021fe7a8
        .extern func_ov004_021ff55c
        .extern func_ov004_021ff97c
        .extern func_ov004_02200b60
        .global func_ov004_021f7954
        .arm
func_ov004_021f7954:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0x4
    mov r6, r0
    mov r7, r1
    mov r0, #0x20
    mov r1, #0x4
    mov r5, r2
    mov r4, r3
    bl func_ov004_021ff97c
    ldr r2, _LIT0
    ldr ip, [sp, #0x18]
    str r0, [r2]
    strb r6, [r0, #0x1b]
    ldr r1, [r2]
    mov r0, r5
    strb r7, [r1, #0x19]
    ldr r3, [r2]
    mov r1, r4
    strb ip, [r3, #0x1a]
    ldr r2, [r2]
    add r2, r2, #0x10
    bl func_ov004_021ff55c
    ldr r1, _LIT1
    mov r0, #0x0
    ldrb r1, [r1, r6]
    mov r2, #0x1
    bl func_ov004_021fe7a8
    mov r2, r5
    ldr r5, _LIT0
    ldr r3, [sp, #0x18]
    ldr r6, [r5]
    mvn r1, #0x0
    str r0, [r6]
    ldr r0, [r5]
    add r3, r4, r3
    ldr r0, [r0]
    bl func_ov004_021fe224
    mov r0, r5
    ldr r0, [r0]
    mvn r1, #0x0
    ldr r0, [r0]
    mov r2, #0x1
    bl func_ov004_021fe1b0
    mov r0, #0x0
    ldr r1, _LIT2
    mov r2, r0
    mov r3, #0x80
    bl func_ov004_02200b60
    mov r1, r5
    ldr r1, [r1]
    str r0, [r1, #0xc]
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_02293c28
_LIT1: .word data_ov004_02209880
_LIT2: .word func_ov004_021f76f4
