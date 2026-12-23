; func_ov004_021ee70c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293958
        .extern func_ov004_021e596c
        .extern func_ov004_021e5980
        .extern func_ov004_021e59e4
        .extern func_ov004_021e7744
        .extern func_ov004_021ee6e0
        .extern func_ov004_021f8988
        .extern func_ov004_021feac4
        .global func_ov004_021ee70c
        .arm
func_ov004_021ee70c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e59e4
    mov r0, #0x14
    bl func_ov004_021f8988
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x29]
    cmp r0, #0x0
    bne .L_58
    mov r0, #0x0
    bl func_ov004_021e5980
.L_58:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x29]
    cmp r0, #0x20
    bne .L_74
    mov r0, #0x0
    bl func_ov004_021e596c
.L_74:
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293958
_LIT1: .word func_ov004_021ee6e0
