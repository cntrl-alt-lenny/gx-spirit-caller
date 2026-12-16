; func_ov000_021b284c - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern GetSystemWork
        .extern data_021040ac
        .extern data_ov000_021c7c8c
        .extern func_020139b4
        .extern func_020139c4
        .extern func_020373cc
        .global func_ov000_021b284c
        .arm
func_ov000_021b284c:
    stmdb sp!, {r3, r4, r5, lr}
    ldr r5, _LIT0
    bl func_020139b4
    add r4, r0, #0xf
    bl GetSystemWork
    ldr r0, [r0, #0x8e8]
    mov r0, r0, lsl #0xd
    movs r0, r0, lsr #0x18
    beq .L_4c
    add r0, r5, #0x1000
    ldr r0, [r0, #0xf84]
    mov r0, r0, lsl #0x1c
    movs r0, r0, lsr #0x1c
    bne .L_4c
    bl GetSystemWork
    ldr r0, [r0, #0x8e8]
    mov r0, r0, lsl #0xd
    mov r4, r0, lsr #0x18
    b .L_58
.L_4c:
    bl func_020139c4
    cmp r0, #0xf
    moveq r4, #0x12
.L_58:
    ldr ip, _LIT1
    mov r2, #0x0
    ldr r1, [ip, #0xb7c]
    mov r0, r4
    str r1, [ip, #0xb80]
    sub r3, r2, #0x1
    mov r1, #0x1
    str r4, [ip, #0xb7c]
    bl func_020373cc
    ldmia sp!, {r3, r4, r5, pc}
_LIT0: .word data_ov000_021c7c8c
_LIT1: .word data_021040ac
