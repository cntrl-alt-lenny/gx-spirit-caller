; func_ov004_021e227c - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0229233c
        .extern data_ov004_02292384
        .extern func_02091680
        .extern func_ov004_021e23ec
        .extern func_ov004_021e267c
        .global func_ov004_021e227c
        .thumb
func_ov004_021e227c:
    push {r4, r5, r6, lr}
    mov r5, #0x1
    bl func_ov004_021e267c
    cmp r0, #0x0
    beq .L_3c
    mov r4, #0x0
    mov r6, #0xa
.L_10:
    add r0, r6, #0x0
    bl func_02091680
    bl func_ov004_021e23ec
    cmp r0, #0x0
    beq .L_38
.L_1e:
    cmp r0, #0x4
    beq .L_30
    cmp r0, #0x5
    beq .L_30
    cmp r0, #0x14
    bne .L_2e
    add r5, r4, #0x0
    b .L_30
.L_2e:
    add r5, r4, #0x0
.L_30:
    bl func_ov004_021e23ec
    cmp r0, #0x0
    bne .L_1e
.L_38:
    cmp r5, #0x0
    bne .L_10
.L_3c:
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x0
    beq .L_50
    ldr r1, _LIT1
    ldr r1, [r1]
    blx r1
    mov r1, #0x0
    ldr r0, _LIT0
    str r1, [r0]
.L_50:
    mov r0, #0x1
    pop {r4, r5, r6}
    pop {r3}
    bx r3
_LIT0: .word data_ov004_02292384
_LIT1: .word data_ov004_0229233c
