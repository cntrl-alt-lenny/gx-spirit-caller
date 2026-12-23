; func_ov004_021e3944 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02208fb8
        .extern data_ov004_02208fd8
        .extern data_ov004_02208fda
        .extern data_ov004_02293b5c
        .extern func_ov004_021e3924
        .extern func_ov004_021e78d0
        .extern func_ov004_021e7f04
        .extern func_ov004_021fedac
        .extern func_ov004_021fee8c
        .extern func_ov004_021fefd0
        .extern func_ov004_021ff18c
        .global func_ov004_021e3944
        .arm
func_ov004_021e3944:
    stmdb sp!, {r4, r5, r6, lr}
    sub sp, sp, #0x10
    mov r5, r0
    mov r0, #0x0
    mov r6, r1
    mov r1, r0
    bl func_ov004_021ff18c
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    mov r1, r6
    bl func_ov004_021e7f04
    mov r6, r0
    bl func_ov004_021e3924
    ldr r3, _LIT1
    mov r1, #0x2
    ldrh r2, [r3, #0x6]
    str r2, [sp]
    str r1, [sp, #0x4]
    str r0, [sp, #0x8]
    str r6, [sp, #0xc]
    ldrh r1, [r3]
    ldrh r2, [r3, #0x2]
    ldrh r3, [r3, #0x4]
    mov r0, r4
    bl func_ov004_021fee8c
    bl func_ov004_021e78d0
    mov r6, r0
    bl func_ov004_021e78d0
    ldr r1, _LIT2
    mov r3, r0, lsl #0x2
    str r1, [sp]
    ldr r1, _LIT3
    ldr r2, _LIT4
    str r5, [sp, #0x4]
    mov ip, r6, lsl #0x2
    ldrh r2, [r2, r3]
    ldrh r1, [r1, ip]
    mov r0, r4
    mov r3, #0x2
    bl func_ov004_021fefd0
    mov r0, r4
    bl func_ov004_021fedac
    add sp, sp, #0x10
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_02293b5c
_LIT1: .word data_ov004_02208fb8
_LIT2: .word 0x00000209
_LIT3: .word data_ov004_02208fd8
_LIT4: .word data_ov004_02208fda
