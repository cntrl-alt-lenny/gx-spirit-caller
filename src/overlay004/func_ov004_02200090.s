; func_ov004_02200090 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c94
        .extern func_02093bfc
        .extern func_02099c24
        .extern func_02099c38
        .extern func_0209a0a4
        .extern func_0209a2b0
        .extern func_0209a3f8
        .extern func_ov004_021ff97c
        .extern func_ov004_02200044
        .global func_ov004_02200090
        .arm
func_ov004_02200090:
    stmdb sp!, {lr}
    sub sp, sp, #0xc
    mov r0, #0x3a
    mov r1, #0x4
    bl func_ov004_021ff97c
    ldr r1, _LIT0
    str r0, [r1]
    add r0, sp, #0x0
    bl func_0209a3f8
    cmp r0, #0x0
    bne .L_30
    bl func_02093bfc
.L_30:
    add r0, sp, #0x0
    bl func_0209a2b0
    ldr r1, _LIT0
    mov r0, #0x0
    ldr r2, [r1]
    mov r1, #0x4
    mov r3, #0x5
    bl func_0209a0a4
    mov r0, #0x2
    bl func_02099c38
    mov r0, #0x2
    bl func_02099c24
    cmp r0, #0x0
    beq .L_6c
    bl func_02093bfc
.L_6c:
    bl func_ov004_02200044
    add sp, sp, #0xc
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c94
