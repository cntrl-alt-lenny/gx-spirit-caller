; func_ov004_021f4880 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220aee8
        .extern data_ov004_02293bf0
        .extern data_ov004_02293bf4
        .extern func_0208ff1c
        .extern func_ov004_021e3650
        .extern func_ov004_021e37f0
        .extern func_ov004_021e3b10
        .extern func_ov004_021e3bb8
        .extern func_ov004_021e7908
        .extern func_ov004_021e7944
        .extern func_ov004_021e7958
        .extern func_ov004_021e8f50
        .extern func_ov004_021f0190
        .extern func_ov004_021f26e8
        .extern func_ov004_021f5860
        .extern func_ov004_021f69b8
        .extern func_ov004_021f8b00
        .extern func_ov004_021f8d70
        .extern func_ov004_021fdd38
        .extern func_ov004_021fe484
        .extern func_ov004_021fed24
        .extern func_ov004_021ff834
        .extern func_ov004_021ff92c
        .global func_ov004_021f4880
        .arm
func_ov004_021f4880:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, pc}
    mov r0, #0x0
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, pc}
    bl func_ov004_021f8d70
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    bl func_ov004_021e3650
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    ldr r4, _LIT0
    mov r5, #0x0
.L_58:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x4]
    cmp r0, #0x0
    beq .L_70
    bl func_ov004_021fe484
.L_70:
    add r5, r5, #0x1
    cmp r5, #0x3
    bcc .L_58
    ldr r4, _LIT0
    mov r5, #0x0
.L_84:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x10]
    cmp r0, #0x0
    beq .L_9c
    bl func_ov004_021fe484
.L_9c:
    add r5, r5, #0x1
    cmp r5, #0x3
    bcc .L_84
    bl func_ov004_021e3bb8
    bl func_ov004_021e37f0
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0]
    bl func_ov004_021fdd38
    ldr r0, _LIT1
    ldr r1, _LIT2
    bl func_ov004_021e3b10
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff834
    mov r0, #0x0
    mov r1, #0x14
    bl func_ov004_021ff834
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x1d]
    cmp r0, #0x2
    bne .L_110
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e7944
    ldr r0, _LIT3
    bl func_ov004_021e7958
    b .L_190
.L_110:
    ldr r0, _LIT4
    ldrb r0, [r0]
    cmp r0, #0x3
    addls pc, pc, r0, lsl #0x2
    b .L_190
    b .L_134
    b .L_134
    b .L_134
    b .L_17c
.L_134:
    mov r0, #0x2
    mov r1, #0x0
    bl func_ov004_021e7944
    bl func_ov004_021f8b00
    ldrb r0, [r0, #0xe7]
    cmp r0, #0xff
    bne .L_15c
    ldr r0, _LIT5
    bl func_ov004_021e7958
    b .L_190
.L_15c:
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e7908
    mov r0, #0x0
    bl func_ov004_021f0190
    ldr r0, _LIT6
    bl func_ov004_021e7958
    b .L_190
.L_17c:
    mov r0, #0x2
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT7
    bl func_ov004_021e7958
.L_190:
    ldr r0, _LIT0
    bl func_ov004_021ff92c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293bf4
_LIT1: .word data_ov004_0220aee8
_LIT2: .word func_0208ff1c
_LIT3: .word func_ov004_021e8f50
_LIT4: .word data_ov004_02293bf0
_LIT5: .word func_ov004_021f5860
_LIT6: .word func_ov004_021f26e8
_LIT7: .word func_ov004_021f69b8
