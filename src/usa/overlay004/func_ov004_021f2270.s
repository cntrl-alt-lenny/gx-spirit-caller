; func_ov004_021f2270 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02209400
        .extern data_ov004_02209418
        .extern data_ov004_02209430
        .extern data_ov004_0220ab28
        .extern data_ov004_0220ab3c
        .extern data_ov004_0220ab54
        .extern data_ov004_0220ab6c
        .extern data_ov004_02293974
        .extern func_0208f630
        .extern func_0208f700
        .extern func_0208f970
        .extern func_0208fe34
        .extern func_0208ff04
        .extern func_ov004_021e38fc
        .extern func_ov004_021e3944
        .extern func_ov004_021f700c
        .extern func_ov004_021f7054
        .extern func_ov004_021fdb14
        .global func_ov004_021f2270
        .arm
func_ov004_021f2270:
    stmdb sp!, {lr}
    sub sp, sp, #0x44
    ldr r3, _LIT0
    add ip, sp, #0x0
    mov r2, #0xb
.L_14:
    ldrb r1, [r3], #0x1
    ldrb r0, [r3], #0x1
    subs r2, r2, #0x1
    strb r1, [ip], #0x1
    strb r0, [ip], #0x1
    bne .L_14
    ldrb r0, [r3]
    ldr r3, _LIT1
    add lr, sp, #0x17
    strb r0, [ip]
    mov r2, #0xa
.L_40:
    ldrb r1, [r3], #0x1
    ldrb r0, [r3], #0x1
    subs r2, r2, #0x1
    strb r1, [lr], #0x1
    strb r0, [lr], #0x1
    bne .L_40
    ldrb r0, [r3]
    ldr ip, _LIT2
    add r3, sp, #0x2c
    strb r0, [lr]
    mov r2, #0xb
.L_6c:
    ldrb r1, [ip], #0x1
    ldrb r0, [ip], #0x1
    subs r2, r2, #0x1
    strb r1, [r3], #0x1
    strb r0, [r3], #0x1
    bne .L_6c
    ldr ip, _LIT3
    ldr r2, _LIT4
    ldrh r3, [ip]
    ldr r0, _LIT5
    ldr r1, _LIT6
    and r3, r3, #0x43
    orr r2, r3, r2
    strh r2, [ip]
    bl func_ov004_021e38fc
    ldr r0, _LIT7
    ldr r1, _LIT8
    bl func_ov004_021e38fc
    ldr r0, _LIT9
    ldr r1, _LIT10
    bl func_ov004_021e38fc
    ldr r1, _LIT11
    add r0, sp, #0x17
    bl func_ov004_021e38fc
    ldr r0, _LIT12
    ldr r1, _LIT13
    bl func_ov004_021e38fc
    add r0, sp, #0x0
    bl func_ov004_021e3944
    mov r1, #0x0
    mov r2, #0x4
    bl func_ov004_021fdb14
    ldr r1, _LIT14
    ldr r2, [r1]
    str r0, [r2, #0x8]
    ldr r0, [r1]
    ldr r0, [r0, #0x8]
    bl func_ov004_021f7054
    bl func_ov004_021f700c
    add r0, sp, #0x17
    bl func_ov004_021e3944
    mov r1, #0x0
    mov r2, #0x4
    bl func_ov004_021fdb14
    ldr r1, _LIT14
    ldr r1, [r1]
    str r0, [r1, #0xc]
    add r0, sp, #0x2c
    bl func_ov004_021e3944
    mov r1, #0x0
    mov r2, #0x4
    bl func_ov004_021fdb14
    ldr r1, _LIT14
    ldr r2, _LIT15
    ldr r3, [r1]
    ldr r1, _LIT16
    str r0, [r3, #0x10]
    ldrh r0, [r2]
    ldr ip, _LIT17
    ldr r3, _LIT18
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [r2]
    ldrh r0, [r1]
    ldr r2, _LIT3
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [r1]
    ldrh r0, [ip]
    ldr r1, _LIT19
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [ip]
    ldrh r0, [r3]
    bic r0, r0, #0x3
    orr r0, r0, #0x2
    strh r0, [r3]
    ldrh r0, [r2]
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [r2]
    ldrh r0, [r1]
    bic r0, r0, #0x3
    orr r0, r0, #0x2
    strh r0, [r1]
    add sp, sp, #0x44
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02209430
_LIT1: .word data_ov004_02209400
_LIT2: .word data_ov004_02209418
_LIT3: .word 0x0400000c
_LIT4: .word 0x00000e18
_LIT5: .word data_ov004_0220ab28
_LIT6: .word func_0208fe34
_LIT7: .word data_ov004_0220ab3c
_LIT8: .word func_0208f630
_LIT9: .word data_ov004_0220ab54
_LIT10: .word func_0208f700
_LIT11: .word func_0208ff04
_LIT12: .word data_ov004_0220ab6c
_LIT13: .word func_0208f970
_LIT14: .word data_ov004_02293974
_LIT15: .word 0x04001008
_LIT16: .word 0x0400100a
_LIT17: .word 0x04000008
_LIT18: .word 0x0400000a
_LIT19: .word 0x0400000e
