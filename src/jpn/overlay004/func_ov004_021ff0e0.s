; func_ov004_021ff0e0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a24
        .extern func_020804c8
        .extern func_02080640
        .extern func_ov004_021fe6b4
        .extern func_ov004_022002a4
        .global func_ov004_021ff0e0
        .arm
func_ov004_021ff0e0:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x8
    ldr r4, _LIT0
    mov r7, r0
    ldr r0, [r4]
    mov r6, r1
    ldr r0, [r0, #0x788]
    mov r5, r2
    mov r8, r3
    bl func_ov004_021fe6b4
    mov r4, r0
    strb r6, [r4, #0x36]
    mul r1, r6, r5
    mov r2, r8
    strb r5, [r4, #0x37]
    mov r0, r7
    add r3, sp, #0x4
    bl func_ov004_022002a4
    str r0, [r4, #0x30]
    ldr r1, [sp, #0x4]
    mov r0, r6
    strh r1, [r4, #0x34]
    mov r1, r5
    bl func_020804c8
    ldr r1, [sp, #0x20]
    cmp r7, #0x1
    str r0, [r1]
    moveq ip, #0x6600000
    ldr r7, [sp, #0x4]
    mov r1, #0x4
    movne ip, #0x6400000
    str r1, [sp]
    mov r0, r4
    mov r2, r6
    mov r3, r5
    add r1, ip, r7, lsl #0x7
    bl func_02080640
    ldr r2, [r4, #0x18]
    mov r0, r4
    mov r1, #0x0
    blx r2
    ldr r0, _LIT0
    ldr r1, [sp, #0x24]
    ldr r2, [r0]
    mov r0, #0xc
    mla r0, r1, r0, r2
    str r4, [r4, #0x20]
    str r0, [r4, #0x24]
    mov r1, #0x1
    str r1, [r4, #0x28]
    mov r0, r4
    str r1, [r4, #0x2c]
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_02293a24
