; func_ov004_021f05fc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022093cc
        .extern data_ov004_02209460
        .extern data_ov004_02209462
        .extern data_ov004_02209464
        .extern data_ov004_02293964
        .extern data_ov004_0229396c
        .extern func_ov004_021e3ad0
        .global func_ov004_021f05fc
        .arm
func_ov004_021f05fc:
    stmdb sp!, {lr}
    sub sp, sp, #0x1c
    ldr ip, _LIT0
    add r3, sp, #0x8
    mov r2, #0x7
.L_14:
    ldrb r1, [ip], #0x1
    ldrb r0, [ip], #0x1
    subs r2, r2, #0x1
    strb r1, [r3], #0x1
    strb r0, [r3], #0x1
    bne .L_14
    ldr r0, _LIT1
    add r1, sp, #0x8
    ldrb r0, [r0]
    ldrb r2, [r1, r0]
    cmp r2, #0x3
    blt .L_70
    mov r3, r2, lsl #0x3
    ldr r1, _LIT2
    ldr r2, _LIT3
    ldr r0, _LIT4
    ldrh r1, [r1, r3]
    ldrh r2, [r2, r3]
    ldrh r3, [r0, r3]
    mov r0, #0x3
    bl func_ov004_021e3ad0
    add sp, sp, #0x1c
    ldmia sp!, {pc}
.L_70:
    ldr r0, _LIT2
    mov r1, r2, lsl #0x3
    add lr, r0, r2, lsl #0x3
    ldrh ip, [r0, r1]
    ldrh r1, [lr, #0x2]
    ldr r0, _LIT5
    ldrh r3, [lr, #0x4]
    strh r1, [sp, #0x2]
    ldrh r2, [sp, #0x2]
    ldrb r1, [r0]
    mov r0, #0x1d
    strh ip, [sp]
    mla r0, r1, r0, r2
    strh r3, [sp, #0x4]
    strh r0, [sp, #0x2]
    ldrh ip, [lr, #0x6]
    ldrh r1, [sp]
    ldrh r2, [sp, #0x4]
    ldrh r3, [sp, #0x2]
    mov r0, #0x1
    strh ip, [sp, #0x6]
    bl func_ov004_021e3ad0
    add sp, sp, #0x1c
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022093cc
_LIT1: .word data_ov004_02293964
_LIT2: .word data_ov004_02209460
_LIT3: .word data_ov004_02209464
_LIT4: .word data_ov004_02209462
_LIT5: .word data_ov004_0229396c
