; func_ov004_021e20c0 - byte-exact Thumb disassembly of USA overlay 4.

        .text
        .extern data_ov004_02292350
        .extern data_ov004_02292354
        .extern func_0206e73c
        .extern func_02091680
        .extern func_ov004_021e23ec
        .extern func_ov004_021e26e4
        .global func_ov004_021e20c0
        .thumb
func_ov004_021e20c0:
    push {r4, r5, r6, lr}
    mov r5, #0x1
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x0
    beq .L_4a
    bl func_ov004_021e26e4
    cmp r0, #0x0
    beq .L_44
    mov r4, #0x0
    mov r6, #0xa
.L_18:
    add r0, r6, #0x0
    bl func_02091680
    bl func_ov004_021e23ec
    cmp r0, #0x0
    beq .L_40
.L_26:
    cmp r0, #0x4
    beq .L_38
    cmp r0, #0x5
    beq .L_38
    cmp r0, #0xe
    bne .L_36
    add r5, r4, #0x0
    b .L_38
.L_36:
    add r5, r4, #0x0
.L_38:
    bl func_ov004_021e23ec
    cmp r0, #0x0
    bne .L_26
.L_40:
    cmp r5, #0x0
    bne .L_18
.L_44:
    mov r1, #0x0
    ldr r0, _LIT0
    str r1, [r0]
.L_4a:
    ldr r0, _LIT1
    ldr r1, [r0]
    cmp r1, #0x0
    beq .L_5a
    mov r1, #0x0
    str r1, [r0]
    bl func_0206e73c
.L_5a:
    pop {r4, r5, r6}
    pop {r3}
    bx r3
_LIT0: .word data_ov004_02292350
_LIT1: .word data_ov004_02292354
