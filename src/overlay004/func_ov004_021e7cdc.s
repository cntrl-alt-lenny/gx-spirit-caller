; func_ov004_021e7cdc - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern FS_Init
        .extern data_ov004_02293b34
        .extern func_020448d8
        .extern func_0208c840
        .extern func_0208c98c
        .extern func_0208c9d4
        .extern func_020931e8
        .extern func_0209361c
        .extern func_02093bfc
        .extern func_0209a4a4
        .extern func_0209bcdc
        .extern func_ov004_021fdfc8
        .extern func_ov004_021fed5c
        .extern func_ov004_021ff92c
        .extern func_ov004_021ff9a0
        .extern func_ov004_021ffa18
        .extern func_ov004_02200090
        .extern func_ov004_02200184
        .extern func_ov004_02200980
        .extern func_ov004_02200c90
        .global func_ov004_021e7cdc
        .arm
func_ov004_021e7cdc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r2, _LIT0
    mov r0, #0x0
    ldrh r1, [r2]
    strh r0, [r2]
    bl func_0208c98c
    ldr r1, _LIT1
    ldr r0, [r1]
    bic r0, r0, #0x10000
    str r0, [r1]
    bl func_020931e8
    cmp r0, #0x0
    bne .L_3c
    bl func_02093bfc
.L_3c:
    bl func_0209361c
    cmp r0, #0x0
    bne .L_4c
    bl func_02093bfc
.L_4c:
    mov r0, #0x0
    bl func_0208c9d4
    bl func_0208c840
    mvn r0, #0x0
    bl FS_Init
    bl func_0209a4a4
    bl func_0209bcdc
    bl func_0208c98c
    ldr r1, _LIT1
    ldr r0, [r1]
    bic r0, r0, #0x10000
    str r0, [r1]
    bl func_ov004_02200980
    ldr r0, _LIT2
    ldr r0, [r0]
    bl func_ov004_021ffa18
    bl func_ov004_02200184
    bl func_ov004_02200c90
    bl func_ov004_021fdfc8
    bl func_ov004_02200090
    bl func_ov004_021fed5c
    mov r0, #0x700
    mov r1, #0x20
    bl func_ov004_021ff9a0
    str r0, [sp]
    bl func_020448d8
    add r0, sp, #0x0
    bl func_ov004_021ff92c
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word 0x04000208
_LIT1: .word 0x04001000
_LIT2: .word data_ov004_02293b34
