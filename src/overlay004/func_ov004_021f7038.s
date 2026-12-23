; func_ov004_021f7038 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c18
        .extern func_020939a4
        .extern func_0209448c
        .extern func_020944a4
        .extern func_ov004_021e3030
        .extern func_ov004_021e3944
        .extern func_ov004_021e3ac0
        .extern func_ov004_021e3e68
        .extern func_ov004_021e7958
        .extern func_ov004_021f6b54
        .extern func_ov004_021f6f38
        .extern func_ov004_021f6f74
        .extern func_ov004_021f8be8
        .extern func_ov004_021f9e90
        .global func_ov004_021f7038
        .arm
func_ov004_021f7038:
    stmdb sp!, {lr}
    sub sp, sp, #0x6c
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f6f74
    mov r0, #0x8
    bl func_ov004_021e3e68
    mov r0, #0x2
    bl func_ov004_021e3ac0
    add r0, sp, #0x16
    bl func_020939a4
    add r1, sp, #0x0
    mov r0, #0x0
    mov r2, #0x16
    bl func_0209448c
    ldrh r2, [sp, #0x2e]
    add r0, sp, #0x1a
    add r1, sp, #0x0
    mov r2, r2, lsl #0x1
    bl func_020944a4
    add r0, sp, #0x0
    mov r1, #0x28
    bl func_ov004_021e3944
    mov r0, #0x0
    bl func_ov004_021e3030
    ldr r0, _LIT1
    bl func_ov004_021f9e90
    mov r0, #0xb
    bl func_ov004_021f8be8
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x6c
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c18
_LIT1: .word func_ov004_021f6b54
_LIT2: .word func_ov004_021f6f38
