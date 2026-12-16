; func_ov000_021b0b44 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c758c
        .extern data_ov000_021c7594
        .extern data_ov000_021c75c4
        .extern data_ov000_021c7a40
        .extern func_0201d47c
        .extern func_0201e5b8
        .extern func_0208e0a0
        .extern func_0208f2a8
        .extern func_0208f2f4
        .extern func_0208f368
        .extern func_02094504
        .extern func_ov000_021ae2cc
        .global func_ov000_021b0b44
        .arm
func_ov000_021b0b44:
    stmdb sp!, {r3, r4, r5, r6, r7, r8, r9, lr}
    sub sp, sp, #0x50
    ldr r0, _LIT0
    ldr r5, _LIT1
    ldr r0, [r0, #0x34]
    ldr r4, _LIT2
    mov r0, r0, lsl #0x8
    movs r0, r0, lsr #0x1f
    beq .L_58
    ldr r0, [r5, #0x2c]
    mov r0, r0, lsl #0x9
    movs r0, r0, lsr #0x1f
    beq .L_58
    bl func_0208f368
    ldr r0, _LIT3
    mov r1, #0x4000
    mov r2, #0x200
    bl func_0208f2f4
    bl func_0208f2a8
    ldr r0, [r5, #0x2c]
    bic r0, r0, #0x400000
    str r0, [r5, #0x2c]
.L_58:
    ldr r0, [r5, #0x2c]
    mov r0, r0, lsl #0xa
    movs r0, r0, lsr #0x1f
    ldrne r0, [r5, #0x4]
    cmpne r0, #0x0
    beq .L_dc
    add r0, sp, #0x28
    bl func_0201d47c
    ldrh r1, [sp, #0x3c]
    ldr r0, [sp, #0x40]
    mvn r6, #0x0
    bic r1, r1, #0xf
    orr r1, r1, #0x6
    strh r1, [sp, #0x3c]
    bic r0, r0, #0x7f
    ldrh r1, [sp, #0x3c]
    bic r0, r0, #0x3f80
    ldr r7, [r5, #0x4]
    orr r2, r1, #0x10
    bic r0, r0, #0x1c000
    orr r1, r0, #0xc000
    mov r3, #0x200
    add r0, sp, #0x28
    str r7, [sp, #0x28]
    str r6, [sp, #0x30]
    str r6, [sp, #0x34]
    strh r3, [sp, #0x38]
    strh r2, [sp, #0x3c]
    str r1, [sp, #0x40]
    bl func_0201e5b8
    ldr r0, [r5, #0x2c]
    bic r0, r0, #0x200000
    str r0, [r5, #0x2c]
.L_dc:
    ldr r0, [r4, #0x25c]
    cmp r0, #0x0
    beq .L_224
    ldr r0, [r4, #0x274]
    mov r1, r0, lsl #0x16
    mov r5, r1, lsr #0x1d
    mov r0, r0, lsl #0x13
    cmp r5, r0, lsr #0x1d
    beq .L_224
    add r0, sp, #0x0
    bl func_0201d47c
    ldrh r0, [sp, #0x26]
    ldrh r2, [sp, #0x14]
    ldrh r1, [sp, #0x24]
    bic r0, r0, #0xff
    orr r0, r0, #0x20
    bic r1, r1, #0xff
    strh r1, [sp, #0x24]
    strh r0, [sp, #0x26]
    bic r2, r2, #0xf
    orr r0, r2, #0x7
    strh r0, [sp, #0x14]
    rsb r0, r5, #0x4
    ldr r8, [sp, #0x18]
    ldrh r3, [sp, #0x24]
    mov r0, r0, lsl #0x10
    ldr r5, [r4, #0x26c]
    mov r2, r0, lsr #0x10
    ldrh r1, [sp, #0x26]
    bic r8, r8, #0x7f
    bic ip, r8, #0x3f80
    bic r0, r1, #0xff00
    orr r1, r0, #0x400
    ldrh r7, [sp, #0x16]
    ldrh r6, [sp, #0x14]
    mov r9, #0x0
    orr r0, r7, #0x4000
    ldr lr, [r4, #0x25c]
    orr r6, r6, #0x10
    mov r8, #0x2040
    mov r7, #0x800
    mov r5, r5, lsl #0x1a
    strh r0, [sp, #0x16]
    movs r0, r5, lsr #0x1f
    ldrh r0, [sp, #0x16]
    bic r3, r3, #0xff00
    mov r2, r2, lsl #0x18
    orr r2, r3, r2, lsr #0x10
    movne r3, #0x2
    orr r0, r0, #0x8000
    str ip, [sp, #0x18]
    strh r1, [sp, #0x26]
    ldr r1, [sp, #0x18]
    strh r2, [sp, #0x24]
    subeq r3, r9, #0x1
    bic r2, r1, #0x1c000
    mov r1, r3, lsl #0x1d
    orr r1, r2, r1, lsr #0xf
    str lr, [sp]
    str r9, [sp, #0x8]
    str r8, [sp, #0xc]
    strh r7, [sp, #0x10]
    strh r6, [sp, #0x14]
    str r1, [sp, #0x18]
    strh r0, [sp, #0x16]
    bl func_0208e0a0
    mov r1, r0
    mov r0, #0x0
    mov r2, #0x100
    bl func_02094504
    add r0, sp, #0x0
    bl func_0201e5b8
    ldr r2, [r4, #0x274]
    ldr r0, [r4, #0x26c]
    mov r1, r2, lsl #0x16
    mov r1, r1, lsr #0x1d
    bic r0, r0, #0x20
    bic r2, r2, #0x1c00
    mov r1, r1, lsl #0x1d
    orr r1, r2, r1, lsr #0x13
    str r1, [r4, #0x274]
    str r0, [r4, #0x26c]
.L_224:
    ldr r1, [r4, #0x26c]
    mov r0, r1, lsl #0x19
    movs r0, r0, lsr #0x1f
    beq .L_28c
    bic r1, r1, #0x40
    add r0, sp, #0x28
    str r1, [r4, #0x26c]
    bl func_0201d47c
    mvn r2, #0x0
    ldrh r1, [sp, #0x3c]
    ldr ip, [r4, #0x260]
    mov r5, #0x600
    ldr r0, [sp, #0x40]
    orr r3, r1, #0x10
    bic r1, r0, #0x1c000
    bic r0, r3, #0xf
    orr r3, r1, #0x8000
    orr r1, r0, #0x7
    add r0, sp, #0x28
    str ip, [sp, #0x28]
    strh r5, [sp, #0x38]
    str r3, [sp, #0x40]
    str r2, [sp, #0x30]
    strh r1, [sp, #0x3c]
    str r2, [sp, #0x34]
    bl func_0201e5b8
.L_28c:
    ldr r0, [r4, #0x26c]
    mov r0, r0, lsl #0x14
    movs r0, r0, lsr #0x1f
    addeq sp, sp, #0x50
    ldmeqia sp!, {r3, r4, r5, r6, r7, r8, r9, pc}
    ldr r0, [r4, #0x270]
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x1c
    bl func_ov000_021ae2cc
    ldr r0, [r4, #0x26c]
    bic r0, r0, #0x800
    str r0, [r4, #0x26c]
    add sp, sp, #0x50
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, pc}
_LIT0: .word data_ov000_021c758c
_LIT1: .word data_ov000_021c7594
_LIT2: .word data_ov000_021c75c4
_LIT3: .word data_ov000_021c7a40
