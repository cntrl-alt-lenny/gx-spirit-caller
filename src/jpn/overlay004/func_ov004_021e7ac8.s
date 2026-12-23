; func_ov004_021e7ac8 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern FS_Init
        .extern data_ov004_022938d4
        .extern func_02044888
        .extern func_0208c758
        .extern func_0208c8a4
        .extern func_0208c8ec
        .extern func_02093100
        .extern func_02093534
        .extern func_02093b08
        .extern func_0209a3b0
        .extern func_0209bbe8
        .extern func_ov004_021fdd68
        .extern func_ov004_021feafc
        .extern func_ov004_021ff6cc
        .extern func_ov004_021ff740
        .extern func_ov004_021ff7b8
        .extern func_ov004_021ffe30
        .extern func_ov004_021fff24
        .extern func_ov004_02200720
        .extern func_ov004_02200a30
        .global func_ov004_021e7ac8
        .arm
func_ov004_021e7ac8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r2, _LIT0
    mov r0, #0x0
    ldrh r1, [r2]
    strh r0, [r2]
    bl func_0208c8a4
    ldr r1, _LIT1
    ldr r0, [r1]
    bic r0, r0, #0x10000
    str r0, [r1]
    bl func_02093100
    cmp r0, #0x0
    bne .L_3c
    bl func_02093b08
.L_3c:
    bl func_02093534
    cmp r0, #0x0
    bne .L_4c
    bl func_02093b08
.L_4c:
    mov r0, #0x0
    bl func_0208c8ec
    bl func_0208c758
    mvn r0, #0x0
    bl FS_Init
    bl func_0209a3b0
    bl func_0209bbe8
    bl func_0208c8a4
    ldr r1, _LIT1
    ldr r0, [r1]
    bic r0, r0, #0x10000
    str r0, [r1]
    bl func_ov004_02200720
    ldr r0, _LIT2
    ldr r0, [r0]
    bl func_ov004_021ff7b8
    bl func_ov004_021fff24
    bl func_ov004_02200a30
    bl func_ov004_021fdd68
    bl func_ov004_021ffe30
    bl func_ov004_021feafc
    mov r0, #0x700
    mov r1, #0x20
    bl func_ov004_021ff740
    str r0, [sp]
    bl func_02044888
    add r0, sp, #0x0
    bl func_ov004_021ff6cc
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word 0x04000208
_LIT1: .word 0x04001000
_LIT2: .word data_ov004_022938d4
