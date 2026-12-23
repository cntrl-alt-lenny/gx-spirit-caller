; func_ov004_021e3944 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02208d48
        .extern data_ov004_02293870
        .extern func_020aadcc
        .extern func_ov004_021e76bc
        .global func_ov004_021e3944
        .arm
func_ov004_021e3944:
    stmdb sp!, {r4, lr}
    mov r4, r0
    ldr r0, _LIT0
    mov r1, r4
    mov r2, #0x3f
    bl func_020aadcc
    ldrb r0, [r4, #0x5]
    cmp r0, #0x78
    ldreq r0, _LIT0
    ldmeqia sp!, {r4, pc}
    bl func_ov004_021e76bc
    ldrb r1, [r4, #0x5]
    cmp r1, #0x79
    bne .L_44
    cmp r0, #0x0
    ldrne r0, _LIT0
    ldmneia sp!, {r4, pc}
.L_44:
    ldr r1, _LIT1
    ldrb r1, [r1, r0]
    ldr r0, _LIT0
    strb r1, [r0, #0x5]
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293870
_LIT1: .word data_ov004_02208d48
