; func_ov004_021e9cdc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0229390c
        .extern data_ov004_02293910
        .extern func_020445c0
        .extern func_ov004_021e3468
        .extern func_ov004_021e349c
        .extern func_ov004_021e7744
        .extern func_ov004_021e9a30
        .extern func_ov004_021e9cb4
        .extern func_ov004_021f8988
        .global func_ov004_021e9cdc
        .arm
func_ov004_021e9cdc:
    stmdb sp!, {lr}
    sub sp, sp, #0x14
    bl func_ov004_021e349c
    cmp r0, #0x0
    beq .L_24
    cmp r0, #0x1
    beq .L_30
    add sp, sp, #0x14
    ldmia sp!, {pc}
.L_24:
    mov r0, #0x7
    bl func_ov004_021f8988
    b .L_90
.L_30:
    add r0, sp, #0x0
    bl func_020445c0
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    beq .L_78
    ldr r2, [sp]
    ldr r1, [sp, #0x4]
    mov r0, #0x0
    cmp r1, r0
    cmpeq r2, r0
    bne .L_78
    mov r0, #0x9
    bl func_ov004_021f8988
    mvn r0, #0x0
    bl func_ov004_021e3468
    add sp, sp, #0x14
    ldmia sp!, {pc}
.L_78:
    mov r0, #0x6
    bl func_ov004_021f8988
    bl func_ov004_021e9a30
    ldr r0, _LIT1
    mov r1, #0x1
    strb r1, [r0]
.L_90:
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0x14
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0229390c
_LIT1: .word data_ov004_02293910
_LIT2: .word func_ov004_021e9cb4
