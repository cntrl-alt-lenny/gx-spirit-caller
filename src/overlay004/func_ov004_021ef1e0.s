; func_ov004_021ef1e0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bbc
        .extern func_ov004_021e7258
        .extern func_ov004_021e7958
        .extern func_ov004_021eecb0
        .extern func_ov004_021eef8c
        .extern func_ov004_021ef138
        .extern func_ov004_021fa898
        .global func_ov004_021ef1e0
        .arm
func_ov004_021ef1e0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e7258
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x15]
    cmp r0, #0x0
    bne .L_3c
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_3c:
    cmp r0, #0x2
    bne .L_70
    mov ip, #0x0
    mov r0, #0x6
    mov r1, #0x3
    mov r2, #0x1
    mvn r3, #0x0
    str ip, [sp]
    bl func_ov004_021fa898
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_70:
    mov ip, #0x0
    mov r0, #0x47
    mov r1, #0x2
    mov r2, #0x1
    mvn r3, #0x0
    str ip, [sp]
    bl func_ov004_021fa898
    ldr r0, _LIT3
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bbc
_LIT1: .word func_ov004_021ef138
_LIT2: .word func_ov004_021eecb0
_LIT3: .word func_ov004_021eef8c
