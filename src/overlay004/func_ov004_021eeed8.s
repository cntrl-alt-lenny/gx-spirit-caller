; func_ov004_021eeed8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022095a4
        .extern data_ov004_02293bbc
        .extern func_ov004_021e78e0
        .extern func_ov004_021e7958
        .extern func_ov004_021ef138
        .extern func_ov004_021ef714
        .extern func_ov004_021fa81c
        .global func_ov004_021eeed8
        .arm
func_ov004_021eeed8:
    stmdb sp!, {lr}
    sub sp, sp, #0x1c
    ldr lr, _LIT0
    add ip, sp, #0x4
    ldmia lr!, {r0, r1, r2, r3}
    stmia ip!, {r0, r1, r2, r3}
    ldr r0, [lr]
    str r0, [ip]
    bl func_ov004_021fa81c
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
    bl func_ov004_021e7958
    add sp, sp, #0x1c
    ldmia sp!, {pc}
.L_68:
    add r0, sp, #0x0
    mov r1, #0x0
    bl func_ov004_021e78e0
    ldr r0, _LIT1
    ldr r2, [sp]
    add r1, sp, #0x4
    ldr r0, [r0]
    ldr r1, [r1, r2, lsl #0x2]
    add r0, r0, #0x8
    blx r1
    ldr r0, _LIT4
    bl func_ov004_021e7958
    add sp, sp, #0x1c
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022095a4
_LIT1: .word data_ov004_02293bbc
_LIT2: .word 0xc1fffcff
_LIT3: .word func_ov004_021ef714
_LIT4: .word func_ov004_021ef138
