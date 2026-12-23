; func_ov004_021f4c5c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209734
        .extern data_ov004_02293bf0
        .extern func_ov004_021e3690
        .extern func_ov004_021f45d8
        .extern func_ov004_021f47f8
        .extern func_ov004_021ffc50
        .extern func_ov004_021ffd4c
        .extern func_ov004_021ffd70
        .global func_ov004_021f4c5c
        .arm
func_ov004_021f4c5c:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r4, _LIT0
    mov r5, #0x0
.L_10:
    mov r0, r4
    bl func_ov004_021ffc50
    cmp r0, #0x0
    beq .L_3c
    mov r0, #0x1
    bl func_ov004_021e3690
    ldr r0, _LIT1
    strb r5, [r0]
    bl func_ov004_021f47f8
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_3c:
    add r5, r5, #0x1
    cmp r5, #0x7
    add r4, r4, #0x8
    bcc .L_10
    mov r0, #0x1
    bl func_ov004_021ffd70
    cmp r0, #0x0
    beq .L_6c
    mov r0, #0x1
    bl func_ov004_021e3690
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_6c:
    mov r0, #0x2
    bl func_ov004_021ffd70
    cmp r0, #0x0
    beq .L_8c
    mov r0, #0x0
    bl func_ov004_021e3690
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_8c:
    mov r0, #0x40
    bl func_ov004_021ffd4c
    cmp r0, #0x0
    beq .L_ac
    mov r0, #0x1
    bl func_ov004_021f45d8
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_ac:
    mov r0, #0x80
    bl func_ov004_021ffd4c
    cmp r0, #0x0
    beq .L_cc
    mov r0, #0x3
    bl func_ov004_021f45d8
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_cc:
    mov r0, #0x20
    bl func_ov004_021ffd4c
    cmp r0, #0x0
    beq .L_ec
    mov r0, #0x0
    bl func_ov004_021f45d8
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_ec:
    mov r0, #0x10
    bl func_ov004_021ffd4c
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    mov r0, #0x2
    bl func_ov004_021f45d8
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02209734
_LIT1: .word data_ov004_02293bf0
