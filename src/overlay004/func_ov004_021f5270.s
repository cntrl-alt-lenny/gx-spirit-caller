; func_ov004_021f5270 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bfc
        .extern data_ov004_02293c00
        .extern data_ov004_02293c04
        .extern func_ov004_021e3650
        .extern func_ov004_021e37f0
        .extern func_ov004_021e3bb8
        .extern func_ov004_021e7908
        .extern func_ov004_021e7944
        .extern func_ov004_021e7958
        .extern func_ov004_021ec5d4
        .extern func_ov004_021f0190
        .extern func_ov004_021f26e8
        .extern func_ov004_021f3c94
        .extern func_ov004_021f423c
        .extern func_ov004_021f50b0
        .extern func_ov004_021fdd38
        .extern func_ov004_021fed24
        .extern func_ov004_021ff834
        .global func_ov004_021f5270
        .arm
func_ov004_021f5270:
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
    bl func_ov004_021e3bb8
    bl func_ov004_021e37f0
    ldr r0, _LIT0
    ldr r0, [r0]
    bl func_ov004_021fdd38
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff834
    mov r0, #0x0
    mov r1, #0x14
    bl func_ov004_021ff834
    ldr r0, _LIT1
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_98
    mov r0, #0x2
    mov r1, #0x0
    bl func_ov004_021e7944
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_98:
    ldr r0, _LIT3
    ldrsb r0, [r0]
    cmp r0, #0x3
    addls pc, pc, r0, lsl #0x2
    b .L_138
    b .L_bc
    b .L_d8
    b .L_f4
    b .L_110
.L_bc:
    mov r0, #0x2
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT4
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_d8:
    mov r0, #0x2
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT5
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_f4:
    mov r0, #0x2
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT6
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_110:
    mov r0, #0x2
    mov r1, #0x0
    bl func_ov004_021e7944
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e7908
    mov r0, #0x1
    bl func_ov004_021f0190
    ldr r0, _LIT7
    bl func_ov004_021e7958
.L_138:
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c04
_LIT1: .word data_ov004_02293c00
_LIT2: .word func_ov004_021f50b0
_LIT3: .word data_ov004_02293bfc
_LIT4: .word func_ov004_021f423c
_LIT5: .word func_ov004_021ec5d4
_LIT6: .word func_ov004_021f3c94
_LIT7: .word func_ov004_021f26e8
