; func_ov000_021b2074 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern Task_InvokeLocked
        .extern data_ov000_021c7c8c
        .extern data_ov000_021c8c8c
        .extern func_ov000_021add44
        .extern func_ov000_021b1e40
        .extern func_ov000_021b32f4
        .global func_ov000_021b2074
        .arm
func_ov000_021b2074:
    stmdb sp!, {r3, r4, r5, lr}
    ldr r1, _LIT0
    mov r5, r0
    ldr r0, [r1, #0xf60]
    ldr r4, _LIT1
    cmp r0, #0x0
    beq .L_28
    add r0, r4, #0x1000
    ldr r0, [r0, #0xf60]
    bl Task_InvokeLocked
.L_28:
    ldr r0, [r5]
    mvn r1, #0x0
    cmp r0, r1
    bne .L_48
    add r0, r4, #0x1000
    mov r1, #0x0
    str r1, [r0, #0xf60]
    b .L_58
.L_48:
    bl func_ov000_021b32f4
    bl func_ov000_021b1e40
    add r1, r4, #0x1000
    str r0, [r1, #0xf60]
.L_58:
    add r0, r4, #0x1000
    ldr r0, [r0, #0xf60]
    ldr r1, [r5, #0x4]
    bl func_ov000_021add44
    mov r0, #0x1
    ldmia sp!, {r3, r4, r5, pc}
_LIT0: .word data_ov000_021c8c8c
_LIT1: .word data_ov000_021c7c8c
