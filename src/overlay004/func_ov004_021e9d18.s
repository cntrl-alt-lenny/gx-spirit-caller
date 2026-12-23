; func_ov004_021e9d18 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b6c
        .extern data_ov004_02293b70
        .extern data_ov004_02293b74
        .extern data_ov004_02293b78
        .extern func_ov004_021e3650
        .extern func_ov004_021e37f0
        .extern func_ov004_021e3bb8
        .extern func_ov004_021e7944
        .extern func_ov004_021e7958
        .extern func_ov004_021e8f50
        .extern func_ov004_021e9420
        .extern func_ov004_021e9c08
        .extern func_ov004_021eafec
        .extern func_ov004_021fdd38
        .extern func_ov004_021fed24
        .extern func_ov004_021ff834
        .extern func_ov004_02200310
        .global func_ov004_021e9d18
        .arm
func_ov004_021e9d18:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e3650
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    ldr r0, _LIT0
    ldr r0, [r0]
    bl func_ov004_02200310
    bl func_ov004_021e3bb8
    bl func_ov004_021e37f0
    ldr r0, _LIT1
    ldr r0, [r0]
    bl func_ov004_021fdd38
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff834
    mov r0, #0x0
    mov r1, #0x14
    bl func_ov004_021ff834
    ldr r0, _LIT2
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_a4
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e7944
    ldr r0, _LIT3
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_a4:
    ldr r0, _LIT4
    ldrb r0, [r0]
    cmp r0, #0x0
    beq .L_cc
    cmp r0, #0x1
    beq .L_e8
    cmp r0, #0x2
    beq .L_104
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_cc:
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT5
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_e8:
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT6
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_104:
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT7
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b78
_LIT1: .word data_ov004_02293b74
_LIT2: .word data_ov004_02293b70
_LIT3: .word func_ov004_021e8f50
_LIT4: .word data_ov004_02293b6c
_LIT5: .word func_ov004_021e9c08
_LIT6: .word func_ov004_021e9420
_LIT7: .word func_ov004_021eafec
