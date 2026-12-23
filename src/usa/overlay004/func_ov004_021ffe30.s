; func_ov004_021ffe30 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a34
        .extern func_02093b08
        .extern func_02099b30
        .extern func_02099b44
        .extern func_02099fb0
        .extern func_0209a1bc
        .extern func_0209a304
        .extern func_ov004_021ff71c
        .extern func_ov004_021ffde4
        .global func_ov004_021ffe30
        .arm
func_ov004_021ffe30:
    stmdb sp!, {lr}
    sub sp, sp, #0xc
    mov r0, #0x3a
    mov r1, #0x4
    bl func_ov004_021ff71c
    ldr r1, _LIT0
    str r0, [r1]
    add r0, sp, #0x0
    bl func_0209a304
    cmp r0, #0x0
    bne .L_30
    bl func_02093b08
.L_30:
    add r0, sp, #0x0
    bl func_0209a1bc
    ldr r1, _LIT0
    mov r0, #0x0
    ldr r2, [r1]
    mov r1, #0x4
    mov r3, #0x5
    bl func_02099fb0
    mov r0, #0x2
    bl func_02099b44
    mov r0, #0x2
    bl func_02099b30
    cmp r0, #0x0
    beq .L_6c
    bl func_02093b08
.L_6c:
    bl func_ov004_021ffde4
    add sp, sp, #0xc
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a34
