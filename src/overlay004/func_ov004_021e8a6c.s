; func_ov004_021e8a6c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b60
        .extern data_ov004_02293b64
        .extern func_ov004_021e37f0
        .extern func_ov004_021e3bb8
        .extern func_ov004_021e7944
        .extern func_ov004_021e7958
        .extern func_ov004_021ea344
        .extern func_ov004_021f50b0
        .extern func_ov004_021fdd38
        .extern func_ov004_021fed24
        .extern func_ov004_021ff834
        .global func_ov004_021e8a6c
        .arm
func_ov004_021e8a6c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e3bb8
    bl func_ov004_021e37f0
    ldr r0, _LIT0
    ldr r0, [r0]
    bl func_ov004_021fdd38
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff834
    mov r0, #0x0
    mov r1, #0x14
    bl func_ov004_021ff834
    ldr r0, _LIT1
    ldrb r0, [r0]
    cmp r0, #0x0
    beq .L_7c
    cmp r0, #0x1
    beq .L_98
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_7c:
    mov r0, #0x1
    mov r1, #0x0
    bl func_ov004_021e7944
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_98:
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e7944
    ldr r0, _LIT3
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b64
_LIT1: .word data_ov004_02293b60
_LIT2: .word func_ov004_021f50b0
_LIT3: .word func_ov004_021ea344
