; func_ov004_021def74 - byte-exact Thumb disassembly of USA overlay 4.

        .text
        .extern data_ov004_0229233c
        .extern data_ov004_02292340
        .extern data_ov004_02292360
        .extern data_ov004_02292368
        .extern data_ov004_02292394
        .extern data_ov004_022923a4
        .extern data_ov004_02292468
        .extern func_02091680
        .extern func_020918f0
        .extern func_020919f8
        .extern func_02091a0c
        .extern func_ov004_021def00
        .extern func_ov004_021e227c
        .global func_ov004_021def74
        .thumb
func_ov004_021def74:
    push {r4, r5, r6, lr}
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x0
    beq .L_76
    ldr r4, _LIT1
    ldr r6, [r4]
    mov r1, #0x1
    ldr r0, _LIT2
    str r1, [r0]
    mov r5, #0x64
    b .L_1e
.L_18:
    add r0, r5, #0x0
    bl func_02091680
.L_1e:
    ldr r0, [r4]
    cmp r0, #0x1
    blt .L_28
    cmp r0, #0x5
    ble .L_18
.L_28:
    ldr r0, _LIT3
    bl func_02091680
    ldr r0, _LIT4
    bl func_020919f8
    cmp r0, #0x0
    bne .L_50
    ldr r4, _LIT4
.L_3a:
    add r0, r4, #0x0
    bl func_020918f0
    add r0, r4, #0x0
    bl func_02091a0c
    add r0, r4, #0x0
    bl func_020919f8
    cmp r0, #0x0
    beq .L_3a
.L_50:
    ldr r0, _LIT5
    ldr r0, [r0]
    cmp r0, #0x0
    beq .L_64
    ldr r1, _LIT6
    ldr r1, [r1]
    blx r1
    mov r1, #0x0
    ldr r0, _LIT5
    str r1, [r0]
.L_64:
    mov r1, #0x0
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    ldr r0, [r0]
    cmp r6, r0
    beq .L_76
    bl func_ov004_021def00
.L_76:
    ldr r0, _LIT7
    ldr r0, [r0]
    cmp r0, #0x0
    ble .L_8e
    bl func_ov004_021e227c
    mov r2, #0x0
    ldr r1, _LIT7
    str r2, [r1]
    pop {r4, r5, r6}
    pop {r3}
    bx r3
.L_8e:
    mov r0, #0x9
    mvn r0, r0
    pop {r4, r5, r6}
    pop {r3}
    bx r3
_LIT0: .word data_ov004_02292394
_LIT1: .word data_ov004_02292368
_LIT2: .word data_ov004_02292340
_LIT3: .word 0x000001f4
_LIT4: .word data_ov004_02292468
_LIT5: .word data_ov004_02292360
_LIT6: .word data_ov004_0229233c
_LIT7: .word data_ov004_022923a4
