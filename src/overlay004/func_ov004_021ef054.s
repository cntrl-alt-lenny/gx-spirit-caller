; func_ov004_021ef054 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209570
        .extern data_ov004_0220957c
        .extern data_ov004_02209584
        .extern data_ov004_02293bbc
        .extern func_ov004_021fedac
        .extern func_ov004_021fee74
        .extern func_ov004_021fee8c
        .global func_ov004_021ef054
        .arm
func_ov004_021ef054:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, lr}
    sub sp, sp, #0x1c
    ldr r0, _LIT0
    ldr r1, _LIT1
    ldrh r4, [r0, #0x4]
    ldrh r3, [r0, #0x6]
    ldrh r6, [r0]
    ldrh r5, [r0, #0x2]
    ldr r0, _LIT2
    ldrh r2, [r1]
    strh r4, [sp, #0x14]
    ldrh r1, [r1, #0x2]
    strh r3, [sp, #0x16]
    ldr r0, [r0]
    strh r6, [sp, #0x10]
    strh r5, [sp, #0x12]
    strh r2, [sp, #0x14]
    strh r1, [sp, #0x16]
    ldr r0, [r0]
    mov r1, #0x0
    bl func_ov004_021fee74
    mov r5, #0x0
    ldr r4, _LIT3
    strh r5, [sp, #0x1a]
    ldr r6, _LIT2
    add r7, sp, #0x18
    mov r9, #0x2
    mov r8, #0x480
.L_70:
    ldr ip, [r6]
    ldrh r0, [sp, #0x16]
    add r1, ip, r5
    ldrb r1, [r1, #0x8]
    strh r1, [sp, #0x18]
    ldrb r1, [r4]
    strh r1, [sp, #0x10]
    str r0, [sp]
    str r9, [sp, #0x4]
    str r8, [sp, #0x8]
    str r7, [sp, #0xc]
    ldrh r2, [sp, #0x12]
    ldrh r3, [sp, #0x14]
    ldr r0, [ip]
    bl func_ov004_021fee8c
    add r5, r5, #0x1
    cmp r5, #0xc
    add r4, r4, #0x1
    blt .L_70
    ldr r0, _LIT2
    ldr r0, [r0]
    ldr r0, [r0]
    bl func_ov004_021fedac
    add sp, sp, #0x1c
    ldmia sp!, {r4, r5, r6, r7, r8, r9, pc}
_LIT0: .word data_ov004_0220957c
_LIT1: .word data_ov004_02209570
_LIT2: .word data_ov004_02293bbc
_LIT3: .word data_ov004_02209584
