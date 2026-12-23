; func_ov004_021eb1d4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0229392c
        .extern func_ov004_021e349c
        .extern func_ov004_021e7744
        .extern func_ov004_021eb1ac
        .extern func_ov004_021f8988
        .global func_ov004_021eb1d4
        .arm
func_ov004_021eb1d4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e349c
    cmp r0, #0x0
    beq .L_38
    cmp r0, #0x1
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r1, _LIT0
    mov r2, #0x1
    mov r0, #0x6
    strb r2, [r1]
    bl func_ov004_021f8988
    b .L_4c
.L_38:
    ldr r1, _LIT0
    mov r2, #0x0
    mov r0, #0x7
    strb r2, [r1]
    bl func_ov004_021f8988
.L_4c:
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0229392c
_LIT1: .word func_ov004_021eb1ac
