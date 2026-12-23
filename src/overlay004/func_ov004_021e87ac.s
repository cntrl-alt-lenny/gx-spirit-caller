; func_ov004_021e87ac - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220a8f8
        .extern data_ov004_0220a910
        .extern data_ov004_0220a920
        .extern data_ov004_0220a934
        .extern data_ov004_0220a948
        .extern data_ov004_0220a95c
        .extern data_ov004_0220a970
        .extern data_ov004_0220a988
        .extern data_ov004_0220a9a0
        .extern data_ov004_0220a9b8
        .extern data_ov004_0220a9d0
        .extern data_ov004_0220a9e8
        .extern data_ov004_0220aa00
        .extern data_ov004_0220aa14
        .extern data_ov004_02293b5c
        .extern func_0208f7e8
        .extern func_0208f850
        .extern func_0208fb90
        .extern func_0208fd30
        .extern func_0208fd90
        .extern func_0208feb4
        .extern func_0208ff1c
        .extern func_0208ff84
        .extern func_0208ffec
        .extern func_ov004_021e3910
        .extern func_ov004_021e3b10
        .extern func_ov004_021e3b58
        .extern func_ov004_021e3dc0
        .extern func_ov004_021e3ed8
        .extern func_ov004_021e7898
        .extern func_ov004_021e78b8
        .extern func_ov004_021e78d0
        .extern func_ov004_021e7958
        .extern func_ov004_021e7f50
        .extern func_ov004_021e7fc8
        .extern func_ov004_021e8768
        .extern func_ov004_021f8b28
        .extern func_ov004_021fe8e4
        .extern func_ov004_021ff890
        .global func_ov004_021e87ac
        .arm
func_ov004_021e87ac:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f8b28
    bl func_ov004_021e7fc8
    bl func_ov004_021e3dc0
    bl func_ov004_021e3ed8
    bl func_ov004_021e3910
    bl func_ov004_021e78d0
    cmp r0, #0x1
    bne .L_4c
    mov r0, #0x2
    bl func_ov004_021e7898
    cmp r0, #0x0
    beq .L_4c
    ldr r0, _LIT0
    bl func_ov004_021e7f50
    ldr r1, _LIT1
    str r0, [r1]
    b .L_64
.L_4c:
    bl func_ov004_021e78d0
    ldr r1, _LIT2
    ldr r0, [r1, r0, lsl #0x2]
    bl func_ov004_021e7f50
    ldr r1, _LIT1
    str r0, [r1]
.L_64:
    ldr r0, _LIT3
    bl func_ov004_021e3b58
    mov r1, r0
    mov r0, #0x1
    bl func_ov004_021fe8e4
    ldr r0, _LIT4
    bl func_ov004_021e3b58
    mov r1, r0
    mov r0, #0x0
    bl func_ov004_021fe8e4
    ldr r0, _LIT5
    ldr r1, _LIT6
    bl func_ov004_021e3b10
    ldr r0, _LIT7
    ldr r1, _LIT8
    bl func_ov004_021e3b10
    ldr r0, _LIT9
    ldr r1, _LIT10
    bl func_ov004_021e3b10
    ldr r0, _LIT11
    ldr r1, _LIT12
    bl func_ov004_021e3b10
    ldr r0, _LIT13
    ldr r1, _LIT14
    bl func_ov004_021e3b10
    ldr r0, _LIT15
    ldr r1, _LIT16
    bl func_ov004_021e3b10
    ldr r0, _LIT17
    ldr r1, _LIT18
    bl func_ov004_021e3b10
    ldr r0, _LIT19
    ldr r1, _LIT20
    bl func_ov004_021e3b10
    bl func_ov004_021e78b8
    cmp r0, #0x0
    beq .L_104
    cmp r0, #0x1
    beq .L_114
    b .L_120
.L_104:
    ldr r0, _LIT21
    ldr r1, _LIT22
    bl func_ov004_021e3b10
    b .L_120
.L_114:
    ldr r0, _LIT23
    ldr r1, _LIT22
    bl func_ov004_021e3b10
.L_120:
    ldr ip, _LIT24
    ldr r3, _LIT25
    ldrh r2, [ip]
    mov r0, #0x1
    mov r1, #0x2
    bic r2, r2, #0x3
    orr r2, r2, #0x3
    strh r2, [ip]
    ldrh r2, [r3]
    bic r2, r2, #0x3
    orr r2, r2, #0x3
    strh r2, [r3]
    ldrh r2, [r3]
    bic r2, r2, #0x3
    orr r2, r2, #0x3
    strh r2, [r3]
    bl func_ov004_021ff890
    mov r0, #0x0
    mov r1, #0x2
    bl func_ov004_021ff890
    ldr r0, _LIT26
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0220a910
_LIT1: .word data_ov004_02293b5c
_LIT2: .word data_ov004_0220a8f8
_LIT3: .word data_ov004_0220a920
_LIT4: .word data_ov004_0220a934
_LIT5: .word data_ov004_0220a948
_LIT6: .word func_0208f850
_LIT7: .word data_ov004_0220a95c
_LIT8: .word func_0208ff84
_LIT9: .word data_ov004_0220a970
_LIT10: .word func_0208fd30
_LIT11: .word data_ov004_0220a988
_LIT12: .word func_0208feb4
_LIT13: .word data_ov004_0220a9a0
_LIT14: .word func_0208f7e8
_LIT15: .word data_ov004_0220a9b8
_LIT16: .word func_0208ffec
_LIT17: .word data_ov004_0220a9d0
_LIT18: .word func_0208fd90
_LIT19: .word data_ov004_0220a9e8
_LIT20: .word func_0208ff1c
_LIT21: .word data_ov004_0220aa00
_LIT22: .word func_0208fb90
_LIT23: .word data_ov004_0220aa14
_LIT24: .word 0x0400100a
_LIT25: .word 0x0400000a
_LIT26: .word func_ov004_021e8768
