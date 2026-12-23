; func_ov004_021e8dec - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293908
        .extern func_ov004_021e7744
        .extern func_ov004_021e8dc0
        .extern func_ov004_021f8988
        .extern func_ov004_021fa5d8
        .extern func_ov004_021fa5ec
        .global func_ov004_021e8dec
        .arm
func_ov004_021e8dec:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fa5d8
    cmp r0, #0x0
    beq .L_38
    cmp r0, #0x1
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0xe
    bl func_ov004_021f8988
    ldr r0, _LIT0
    mov r1, #0x1
    strb r1, [r0]
    b .L_40
.L_38:
    mov r0, #0x7
    bl func_ov004_021f8988
.L_40:
    bl func_ov004_021fa5ec
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293908
_LIT1: .word func_ov004_021e8dc0
