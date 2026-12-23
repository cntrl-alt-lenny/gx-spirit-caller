; func_ov004_021eec78 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02209344
        .extern data_ov004_0229395c
        .extern func_ov004_021e76cc
        .extern func_ov004_021e7744
        .extern func_ov004_021eeed8
        .extern func_ov004_021ef4b4
        .extern func_ov004_021fa5bc
        .global func_ov004_021eec78
        .arm
func_ov004_021eec78:
    stmdb sp!, {lr}
    sub sp, sp, #0x1c
    ldr lr, _LIT0
    add ip, sp, #0x4
    ldmia lr!, {r0, r1, r2, r3}
    stmia ip!, {r0, r1, r2, r3}
    ldr r0, [lr]
    str r0, [ip]
    bl func_ov004_021fa5bc
    cmp r0, #0x0
    addne sp, sp, #0x1c
    ldmneia sp!, {pc}
    ldr r0, _LIT1
    ldr r1, [r0]
    ldrb r0, [r1, #0x15]
    cmp r0, #0x0
    bne .L_68
    ldr r3, [r1, #0x4]
    ldr r1, _LIT2
    ldr r2, [r3]
    ldr r0, _LIT3
    and r1, r2, r1
    str r1, [r3]
    bl func_ov004_021e7744
    add sp, sp, #0x1c
    ldmia sp!, {pc}
.L_68:
    add r0, sp, #0x0
    mov r1, #0x0
    bl func_ov004_021e76cc
    ldr r0, _LIT1
    ldr r2, [sp]
    add r1, sp, #0x4
    ldr r0, [r0]
    ldr r1, [r1, r2, lsl #0x2]
    add r0, r0, #0x8
    blx r1
    ldr r0, _LIT4
    bl func_ov004_021e7744
    add sp, sp, #0x1c
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02209344
_LIT1: .word data_ov004_0229395c
_LIT2: .word 0xc1fffcff
_LIT3: .word func_ov004_021ef4b4
_LIT4: .word func_ov004_021eeed8
