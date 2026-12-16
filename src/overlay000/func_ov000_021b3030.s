; func_ov000_021b3030 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern OS_SPrintf
        .extern data_ov000_021b57fc
        .extern data_ov000_021be6dc
        .extern data_ov000_021c7364
        .extern func_02006b10
        .global func_ov000_021b3030
        .arm
func_ov000_021b3030:
    stmdb sp!, {r3, r4, lr}
    sub sp, sp, #0x4
    mov r4, #0x64
    mla ip, r1, r4, r2
    mov r4, r0
    mov r0, #0x0
    ldr r2, _LIT0
    sub r1, r3, #0x1
    mov lr, r0
    add r2, r2, r1, lsl #0x5
    b .L_30
.L_2c:
    add lr, lr, #0x1
.L_30:
    mov r1, lr, lsl #0x1
    ldrh r1, [r2, r1]
    cmp r1, #0x0
    beq .L_48
    cmp r1, ip
    ble .L_2c
.L_48:
    cmp lr, #0x0
    addle sp, sp, #0x4
    ldmleia sp!, {r3, r4, pc}
    sub r1, lr, #0x1
    mov r1, r1, lsl #0x1
    ldrh lr, [r2, r1]
    cmp lr, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r3, r4, pc}
    ldr r2, [sp, #0x10]
    ldr r0, _LIT1
    ldr r1, _LIT2
    ldr ip, [r0, r2, lsl #0x2]
    mov r2, r3
    mov r0, r4
    mov r3, lr
    str ip, [sp]
    bl OS_SPrintf
    mov r0, r4
    bl func_02006b10
    add sp, sp, #0x4
    ldmia sp!, {r3, r4, pc}
_LIT0: .word data_ov000_021b57fc
_LIT1: .word data_ov000_021be6dc
_LIT2: .word data_ov000_021c7364
