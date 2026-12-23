; func_ov004_021eabb4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293920
        .extern func_ov004_021e349c
        .extern func_ov004_021e7744
        .extern func_ov004_021eab8c
        .extern func_ov004_021f8988
        .global func_ov004_021eabb4
        .arm
func_ov004_021eabb4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e349c
    cmp r0, #0x0
    beq .L_24
    cmp r0, #0x1
    beq .L_30
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_24:
    mov r0, #0x7
    bl func_ov004_021f8988
    b .L_44
.L_30:
    mov r0, #0x6
    bl func_ov004_021f8988
    ldr r0, _LIT0
    mov r1, #0x1
    strb r1, [r0]
.L_44:
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293920
_LIT1: .word func_ov004_021eab8c
