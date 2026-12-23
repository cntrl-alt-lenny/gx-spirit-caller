; func_ov004_021f109c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220ad50
        .extern data_ov004_02293bd4
        .extern func_020aeda4
        .extern func_ov004_021feec4
        .global func_ov004_021f109c
        .arm
func_ov004_021f109c:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x30
    mov ip, r0
    ldrb r2, [ip, #0x1]
    mov r4, r1
    add r0, sp, #0xc
    str r2, [sp]
    ldrb r3, [ip, #0x2]
    ldr r2, _LIT0
    mov r1, #0x10
    str r3, [sp, #0x4]
    ldrb r3, [ip, #0x3]
    str r3, [sp, #0x8]
    ldrb r3, [ip]
    bl func_020aeda4
    mov r2, #0x7
    mov r0, #0x1d
    mul r1, r4, r0
    str r2, [sp]
    add r0, sp, #0xc
    str r0, [sp, #0x4]
    mov r2, #0x1
    str r2, [sp, #0x8]
    ldr r0, _LIT1
    add r2, r1, #0x8
    ldr r0, [r0]
    mov r1, #0x5f
    ldr r0, [r0, #0x14]
    mov r3, #0x2
    bl func_ov004_021feec4
    add sp, sp, #0x30
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_0220ad50
_LIT1: .word data_ov004_02293bd4
