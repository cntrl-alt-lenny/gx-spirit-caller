; func_ov004_021e9ef0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b6c
        .extern data_ov004_02293b70
        .extern func_02044610
        .extern func_ov004_021e367c
        .extern func_ov004_021e36b0
        .extern func_ov004_021e7958
        .extern func_ov004_021e9c44
        .extern func_ov004_021e9ec8
        .extern func_ov004_021f8be8
        .global func_ov004_021e9ef0
        .arm
func_ov004_021e9ef0:
    stmdb sp!, {lr}
    sub sp, sp, #0x14
    bl func_ov004_021e36b0
    cmp r0, #0x0
    beq .L_24
    cmp r0, #0x1
    beq .L_30
    add sp, sp, #0x14
    ldmia sp!, {pc}
.L_24:
    mov r0, #0x7
    bl func_ov004_021f8be8
    b .L_90
.L_30:
    add r0, sp, #0x0
    bl func_02044610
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
    bl func_ov004_021f8be8
    mvn r0, #0x0
    bl func_ov004_021e367c
    add sp, sp, #0x14
    ldmia sp!, {pc}
.L_78:
    mov r0, #0x6
    bl func_ov004_021f8be8
    bl func_ov004_021e9c44
    ldr r0, _LIT1
    mov r1, #0x1
    strb r1, [r0]
.L_90:
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x14
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b6c
_LIT1: .word data_ov004_02293b70
_LIT2: .word func_ov004_021e9ec8
