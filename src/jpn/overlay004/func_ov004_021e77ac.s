; func_ov004_021e77ac - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_0208c79c
        .extern func_0208c7c8
        .extern func_0208c7e4
        .extern func_0208c858
        .extern func_0208c8ec
        .extern func_0208cfd4
        .extern func_0208d050
        .extern func_0208d7d8
        .extern func_0208d944
        .extern func_0208e2f4
        .extern func_ov004_021fe474
        .extern func_ov004_021ff20c
        .extern func_ov004_022001c0
        .extern func_ov004_02200420
        .global func_ov004_021e77ac
        .arm
func_ov004_021e77ac:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r0, #0x0
    bl func_0208c8ec
    mov r0, #0x1
    bl func_0208d944
    mov r0, #0x2
    bl func_0208d7d8
    mov r1, #0x0
    mov r2, r1
    mov r0, #0x1
    bl func_0208c7e4
    mov r3, #0x4000000
    ldr r1, [r3]
    ldr r0, _LIT0
    bic r1, r1, #0x1f00
    str r1, [r3]
    ldr r2, [r3]
    mov r1, #0x0
    bic r2, r2, #0xe000
    str r2, [r3]
    bl func_0208c79c
    mov r3, #0x4000000
    ldr r2, [r3]
    ldr r0, _LIT1
    ldr r1, _LIT2
    and r0, r2, r0
    orr r0, r0, r1
    str r0, [r3]
    ldr r3, _LIT3
    ldr r2, _LIT4
    ldrh r0, [r3]
    ldr r1, _LIT5
    ldr r5, _LIT6
    bic r0, r0, #0x40
    strh r0, [r3]
    ldrh r0, [r2]
    mov ip, #0x0
    ldr r4, _LIT7
    bic r0, r0, #0x40
    strh r0, [r2]
    ldrh r0, [r1]
    ldr r3, _LIT8
    ldr r2, _LIT9
    bic r0, r0, #0x40
    strh r0, [r1]
    ldrh lr, [r5]
    ldr r1, _LIT10
    ldr r0, _LIT11
    bic lr, lr, #0x40
    strh lr, [r5]
    str ip, [r4]
    str ip, [r3]
    str ip, [r2]
    str ip, [r1]
    mov r1, #0x3f
    mov r2, #0x10
    bl func_0208e2f4
    mov r0, #0x80
    bl func_0208d050
    mov r0, #0x100
    bl func_0208cfd4
    mov r0, #0x0
    bl func_0208c7c8
    ldr r1, _LIT12
    ldr r0, [r1]
    bic r0, r0, #0x1f00
    str r0, [r1]
    ldr r0, [r1]
    bic r0, r0, #0xe000
    str r0, [r1]
    ldr r0, _LIT13
    mov r1, #0x0
    bl func_0208c79c
    ldr r3, _LIT12
    ldr r0, _LIT1
    ldr r1, [r3]
    ldr r2, _LIT14
    and r0, r1, r0
    orr r0, r0, #0x10
    str r0, [r3]
    ldrh r0, [r2]
    ldr r1, _LIT15
    ldr r3, _LIT16
    bic r0, r0, #0x40
    strh r0, [r2]
    ldrh r0, [r1]
    ldr r4, _LIT17
    ldr r2, _LIT18
    bic r0, r0, #0x40
    strh r0, [r1]
    ldrh r0, [r3]
    mov ip, #0x0
    ldr r1, _LIT19
    bic r0, r0, #0x40
    strh r0, [r3]
    ldrh lr, [r4]
    ldr r0, _LIT20
    ldr r3, _LIT21
    bic lr, lr, #0x40
    strh lr, [r4]
    str ip, [r2]
    str ip, [r1]
    str ip, [r0]
    ldr r0, _LIT22
    mov r1, #0x3f
    mov r2, #0x10
    str ip, [r3]
    bl func_0208e2f4
    ldr r3, _LIT3
    ldr r2, _LIT4
    ldrh r1, [r3]
    ldr r0, _LIT23
    ldr lr, _LIT5
    and r1, r1, #0x43
    orr r1, r1, #0xc00
    strh r1, [r3]
    ldrh r1, [r2]
    mov ip, r5
    ldr r3, _LIT14
    and r1, r1, #0x43
    orr r0, r1, r0
    strh r0, [r2]
    ldrh r0, [lr]
    ldr r2, _LIT15
    ldr r1, _LIT16
    and r0, r0, #0x43
    orr r0, r0, #0xe10
    strh r0, [lr]
    ldrh r0, [ip]
    and r0, r0, #0x43
    orr r0, r0, #0xf10
    strh r0, [ip]
    ldrh r0, [r3]
    and r0, r0, #0x43
    orr r0, r0, #0xc00
    strh r0, [r3]
    ldrh r0, [r2]
    and r0, r0, #0x43
    orr r0, r0, #0xd00
    strh r0, [r2]
    ldrh r0, [r1]
    and r0, r0, #0x43
    orr r0, r0, #0xe00
    strh r0, [r1]
    mov r3, r4
    ldrh r0, [r3]
    mov r2, #0x4000000
    ldr r1, _LIT24
    and r0, r0, #0x43
    orr r0, r0, #0xf00
    strh r0, [r3]
    ldr r0, [r2]
    bic r0, r0, #0x38000000
    str r0, [r2]
    ldr r0, [r2]
    bic r0, r0, #0x7000000
    str r0, [r2]
    ldrh r0, [r1]
    bic r0, r0, #0x8000
    strh r0, [r1]
    bl func_ov004_021ff20c
    bl func_ov004_022001c0
    bl func_ov004_02200420
    bl func_ov004_021fe474
    bl func_0208c858
    ldr r2, _LIT12
    mov r0, #0x1
    ldr r1, [r2]
    orr r1, r1, #0x10000
    str r1, [r2]
    bl func_0208c8ec
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word 0x0400006c
_LIT1: .word 0xffcfffef
_LIT2: .word 0x00200010
_LIT3: .word 0x04000008
_LIT4: .word 0x0400000a
_LIT5: .word 0x0400000c
_LIT6: .word 0x0400000e
_LIT7: .word 0x04000010
_LIT8: .word 0x04000014
_LIT9: .word 0x04000018
_LIT10: .word 0x0400001c
_LIT11: .word 0x04000050
_LIT12: .word 0x04001000
_LIT13: .word 0x0400106c
_LIT14: .word 0x04001008
_LIT15: .word 0x0400100a
_LIT16: .word 0x0400100c
_LIT17: .word 0x0400100e
_LIT18: .word 0x04001010
_LIT19: .word 0x04001014
_LIT20: .word 0x04001018
_LIT21: .word 0x0400101c
_LIT22: .word 0x04001050
_LIT23: .word 0x00000d08
_LIT24: .word 0x04000304
