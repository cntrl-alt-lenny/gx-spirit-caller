; func_ov004_021eef80 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0229395c
        .extern func_ov004_021e7044
        .extern func_ov004_021e7744
        .extern func_ov004_021eea50
        .extern func_ov004_021eed2c
        .extern func_ov004_021eeed8
        .extern func_ov004_021fa638
        .global func_ov004_021eef80
        .arm
func_ov004_021eef80:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e7044
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x15]
    cmp r0, #0x0
    bne .L_3c
    ldr r0, _LIT1
    bl func_ov004_021e7744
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
    bl func_ov004_021fa638
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_70:
    mov ip, #0x0
    mov r0, #0x47
    mov r1, #0x2
    mov r2, #0x1
    mvn r3, #0x0
    str ip, [sp]
    bl func_ov004_021fa638
    ldr r0, _LIT3
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0229395c
_LIT1: .word func_ov004_021eeed8
_LIT2: .word func_ov004_021eea50
_LIT3: .word func_ov004_021eed2c
