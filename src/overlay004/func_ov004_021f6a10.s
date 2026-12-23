; func_ov004_021f6a10 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c18
        .extern func_ov004_021e3638
        .extern func_ov004_021e7958
        .extern func_ov004_021f6b54
        .extern func_ov004_021f6de0
        .extern func_ov004_021f6eb0
        .extern func_ov004_021f8be8
        .extern func_ov004_021f9d40
        .extern func_ov004_021fa81c
        .global func_ov004_021f6a10
        .arm
func_ov004_021f6a10:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fa81c
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x1
    bne .L_38
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_38:
    mov r0, #0xb
    bl func_ov004_021f8be8
    bl func_ov004_021e3638
    ldr r1, _LIT0
    mov r2, #0x0
    ldr r0, _LIT2
    strb r2, [r1]
    bl func_ov004_021f9d40
    ldr r0, _LIT3
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c18
_LIT1: .word func_ov004_021f6de0
_LIT2: .word func_ov004_021f6b54
_LIT3: .word func_ov004_021f6eb0
