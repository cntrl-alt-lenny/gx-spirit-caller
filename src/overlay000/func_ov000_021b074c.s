; func_ov000_021b074c - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern Copy32
        .extern Task_Invoke
        .extern Task_InvokeLocked
        .extern Task_PostLocked
        .extern data_ov000_021c758c
        .extern data_ov000_021c7594
        .extern data_ov000_021c7840
        .extern data_ov000_021c7a40
        .extern func_02006c0c
        .extern func_0201d47c
        .extern func_0201d4b4
        .extern func_0201d530
        .extern func_0201d620
        .extern func_0201e5b8
        .extern func_02094504
        .extern func_ov000_021ab4bc
        .extern func_ov000_021ab4ec
        .extern func_ov000_021af780
        .extern func_ov000_021af7a8
        .extern func_ov000_021b11ac
        .global func_ov000_021b074c
        .arm
func_ov000_021b074c:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, lr}
    sub sp, sp, #0x4c
    ldr r3, _LIT0
    mov r9, r0
    ldr r0, [r3, #0x34]
    mov r8, r1
    bic r0, r0, #0x800000
    str r0, [r3, #0x34]
    ldr r0, [r3, #0xc]
    mov r7, r2
    cmp r0, #0x0
    ldr r4, _LIT1
    mov r5, #0x5
    mov r6, #0x2
    beq .L_58
    ldr r0, [r4, #0x4]
    bl Task_Invoke
    ldr r0, [r4, #0x8]
    bl Task_Invoke
    mov r0, #0x0
    str r0, [r4, #0x8]
    str r0, [r4, #0x4]
.L_58:
    mov r1, #0x0
    ldr r0, _LIT2
    str r1, [r4, #0x1c]
    str r1, [r0]
    cmp r8, #0x33
    beq .L_80
    cmp r8, #0x40
    bne .L_88
    bl func_ov000_021af780
    b .L_a0
.L_80:
    bl func_ov000_021af7a8
    b .L_a0
.L_88:
    ldr r1, [r4, #0x20]
    ldr r0, [r4, #0x24]
    bic r1, r1, #0xff0
    bic r0, r0, #0x3c000000
    str r1, [r4, #0x20]
    str r0, [r4, #0x24]
.L_a0:
    ldr r1, [r4, #0x28]
    ldr r0, [r4, #0x24]
    bic r2, r1, #0xff
    and r1, r9, #0xff
    orr r1, r2, r1
    bic r2, r1, #0xff00
    mov r1, r8, lsl #0x18
    orr r1, r2, r1, lsr #0x10
    mov r0, r0, lsl #0x2
    bic r2, r1, #0x1f0000
    mov r1, r7, lsl #0x1b
    orr r1, r2, r1, lsr #0xb
    mov r0, r0, lsr #0x1c
    bic r1, r1, #0x1e00000
    mov r0, r0, lsl #0x1c
    orr r0, r1, r0, lsr #0x7
    str r0, [r4, #0x28]
    add ip, sp, #0x4
    mov r0, r9
    mov r1, r8
    mov r2, r7
    mov r3, #0x0
    str ip, [sp]
    bl func_ov000_021b11ac
    ldr r2, _LIT3
    mov r0, #0x5
    ldrh r1, [r2]
    and r1, r1, #0x43
    orr r1, r1, #0x680
    orr r1, r1, r5, lsl #0x2
    orr r1, r1, #0x2000
    strh r1, [r2]
    bl func_0201d4b4
    add r1, r0, #0x800
    mov r0, #0x0
    mov r2, #0x800
    bl func_02094504
    mov r0, #0x5
    bl func_0201d530
    mov r1, r0
    mov r0, #0x0
    mov r2, #0x20
    bl func_02094504
    add r0, sp, #0x24
    bl func_0201d47c
    add r0, sp, #0x4
    mov r1, #0x4
    mov r2, #0x0
    bl func_02006c0c
    mov r3, #0x0
    ldrh r1, [sp, #0x38]
    str r0, [sp, #0x24]
    ldr r0, [sp, #0x3c]
    bic r1, r1, #0xf
    orr r1, r1, #0x5
    strh r1, [sp, #0x38]
    bic r0, r0, #0x7f
    ldrh r1, [sp, #0x38]
    bic r0, r0, #0x3f80
    str r0, [sp, #0x3c]
    orr r2, r1, #0x10
    bic r0, r0, #0x1c000
    orr r1, r0, #0x1c000
    add r0, sp, #0x24
    str r3, [sp, #0x2c]
    str r3, [sp, #0x30]
    strh r3, [sp, #0x34]
    strh r2, [sp, #0x38]
    str r1, [sp, #0x3c]
    bl func_0201e5b8
    ldr r2, _LIT3
    ldr r1, _LIT4
    ldrh r0, [r2]
    bic r0, r0, #0x3
    orr r0, r0, #0x2
    strh r0, [r2]
    ldr r0, [sp, #0x24]
    bl func_0201d620
    mov r5, r0
    ldr r1, _LIT5
    add r0, r5, #0xc
    mov r2, #0x200
    bl Copy32
    ldr r1, _LIT6
    add r0, r5, #0xc
    mov r2, #0x200
    bl Copy32
    ldr r1, [r4, #0x2c]
    ldr r0, [sp, #0x24]
    orr r1, r1, #0xc00000
    str r1, [r4, #0x2c]
    bl Task_InvokeLocked
    ldr r0, [r4, #0x24]
    mov r0, r0, lsl #0x2
    mov r0, r0, lsr #0x1c
    cmp r0, #0x4
    addls pc, pc, r0, lsl #0x2
    b .L_370
    b .L_370
    b .L_23c
    b .L_23c
    b .L_23c
    b .L_23c
.L_23c:
    ldr r5, _LIT7
    add r2, sp, #0x4
    ldrh r3, [r5]
    mov r0, r9
    mov r1, r8
    and r3, r3, #0x43
    orr r3, r3, #0x780
    orr r3, r3, r6, lsl #0x2
    orr r3, r3, #0x2000
    strh r3, [r5]
    str r2, [sp]
    ldr r3, [r4, #0x24]
    mov r2, r7
    mov r3, r3, lsl #0x2
    mov r3, r3, lsr #0x1c
    bl func_ov000_021b11ac
    mov r0, #0x6
    bl func_0201d4b4
    mov r1, r0
    mov r0, #0x0
    mov r2, #0x800
    bl func_02094504
    add r0, sp, #0x24
    bl func_0201d47c
    add r0, sp, #0x4
    mov r1, #0x4
    mov r2, #0x0
    bl func_02006c0c
    mov r1, #0x0
    ldrh r2, [sp, #0x38]
    str r0, [sp, #0x24]
    ldr r0, [sp, #0x3c]
    bic r2, r2, #0xf
    orr r2, r2, #0x6
    bic r0, r0, #0x7f
    bic r0, r0, #0x3f80
    bic r0, r0, #0x1c000
    orr r0, r0, #0x1c000
    str r0, [sp, #0x3c]
    mov r0, #0x200
    strh r0, [sp, #0x34]
    strh r2, [sp, #0x38]
    str r1, [sp, #0x2c]
    str r1, [sp, #0x30]
    ldrh r1, [sp, #0x38]
    add r0, sp, #0x24
    orr r1, r1, #0x10
    strh r1, [sp, #0x38]
    bl func_0201e5b8
    ldr r1, [sp, #0x24]
    mov r0, #0x1
    str r1, [r4, #0x4]
    mov r1, #0x2
    bl func_ov000_021ab4bc
    ldr r0, [r4, #0x2c]
    mov r2, r5
    orr r0, r0, #0x200000
    str r0, [r4, #0x2c]
    ldrh r0, [r2]
    ldr r1, _LIT4
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [r2]
    ldr r0, [sp, #0x24]
    bl func_0201d620
    mov r5, r0
    mov r0, #0x200
    mov r1, #0x4
    mov r2, #0x0
    bl Task_PostLocked
    mov r1, r0
    add r0, r5, #0xc
    mov r2, #0x200
    str r1, [r4, #0x8]
    bl Copy32
    add sp, sp, #0x4c
    ldmia sp!, {r4, r5, r6, r7, r8, r9, pc}
.L_370:
    mov r0, #0x1
    mov r1, #0x2
    bl func_ov000_021ab4ec
    ldr r0, [r4, #0x2c]
    mov r1, #0x0
    bic r0, r0, #0x200000
    str r1, [r4, #0x4]
    str r0, [r4, #0x2c]
    add sp, sp, #0x4c
    ldmia sp!, {r4, r5, r6, r7, r8, r9, pc}
_LIT0: .word data_ov000_021c758c
_LIT1: .word data_ov000_021c7594
_LIT2: .word 0x04001010
_LIT3: .word 0x04001008
_LIT4: .word 0x50414c54
_LIT5: .word data_ov000_021c7840
_LIT6: .word data_ov000_021c7a40
_LIT7: .word 0x0400100a
