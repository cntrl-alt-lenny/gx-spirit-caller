; Ov004_DrawDialogButtons — whole-function ship-as-.s (GLOBAL_ASM endgame, brief 302):
; the original disassembly emitted verbatim as a byte-exact mwasm TU.
; For reg-alloc-walled functions with no C match (brief 294 endgame).

        .text
        .extern SpriteList_Add
        .extern Touch_GetPoint
        .extern Touch_IsHeldRaw
        .extern MIi_CpuCopy16
        .global Ov004_DrawDialogButtons
        .arm
Ov004_DrawDialogButtons:
    stmdb sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x10
    ldr r1, [r0, #0xc]
    ldr r2, [r0]
    rsb r1, r1, #0xc0
    add r1, r1, r1, lsr #0x1f
    mov r1, r1, asr #0x1
    ldr r3, [r0, #0x10]
    sub r1, r1, #0x8
    cmp r2, #0x2
    add r4, r3, r1
    bne .L_588
    ldr r1, [r0, #0x18]
    ldr r6, [r0, #0x8]
    and r1, r1, #0xf
    sub r0, r1, #0x2
    cmp r0, #0x1
    bhi .L_470
    add r0, sp, #0xc
    add r1, sp, #0x8
    add r5, r4, #0x5
    bl Touch_GetPoint
    ldr r0, [sp, #0xc]
    mov r6, #0x0
    cmp r0, #0x68
    ldrge r1, [sp, #0x8]
    cmpge r1, r5
    blt .L_414
    cmp r0, #0x98
    addlt r0, r5, #0x12
    cmplt r1, r0
    movlt r6, #0x1
.L_414:
    mov r5, #0x400
    bl Touch_IsHeldRaw
    cmp r0, #0x0
    cmpne r6, #0x0
    movne r5, #0x800
    mov r0, r5, asr #0x6
    add r0, r5, r0, lsr #0x19
    mov r0, r0, asr #0x7
    orr r2, r0, #0x400
    sub r1, r4, #0x2
    ldr r0, _LIT0
    and r1, r1, #0xff
    orr r3, r1, r0
    mov r0, #0x2
    mov r1, #0x0
    str r3, [sp]
    strh r2, [sp, #0x4]
    bl SpriteList_Add
    mov r1, r0
    add r0, sp, #0x0
    mov r2, #0x6
    bl MIi_CpuCopy16
    b .L_588
.L_470:
    cmp r1, #0x4
    bne .L_588
    add r0, sp, #0xc
    add r1, sp, #0x8
    add r9, r4, #0x5
    bl Touch_GetPoint
    sub r0, r4, #0x2
    and r0, r0, #0xff
    orr fp, r0, #0x4000
    mov r5, #0x0
    mov r7, r5
    orr fp, fp, #-1073741824
    add r4, r9, #0x12
.L_4a4:
    cmp r6, #0x0
    mov r8, #0x0
    beq .L_4f4
    ldr r1, [sp, #0xc]
    cmp r1, #0xa0
    ldrge r0, [sp, #0x8]
    cmpge r0, r9
    blt .L_4d0
    cmp r1, #0xd0
    cmplt r0, r4
    movlt r8, #0x1
.L_4d0:
    add r0, r7, r7, lsr #0x1f
    mov r0, r0, asr #0x1
    rsb sl, r0, #0x400
    bl Touch_IsHeldRaw
    cmp r0, #0x0
    cmpne r8, #0x0
    movne sl, #0x800
    mov r0, #0x9c
    b .L_534
.L_4f4:
    ldr r1, [sp, #0xc]
    cmp r1, #0x30
    ldrge r0, [sp, #0x8]
    cmpge r0, r9
    blt .L_514
    cmp r1, #0x60
    cmplt r0, r4
    movlt r8, #0x1
.L_514:
    add r0, r7, r7, lsr #0x1f
    mov r0, r0, asr #0x1
    rsb sl, r0, #0x400
    bl Touch_IsHeldRaw
    cmp r0, #0x0
    cmpne r8, #0x0
    movne sl, #0x800
    mov r0, #0x2c
.L_534:
    sub r0, r0, #0x4
    mov r0, r0, lsl #0x17
    orr r0, fp, r0, lsr #0x7
    str r0, [sp]
    mov r0, sl, asr #0x6
    add r0, sl, r0, lsr #0x19
    mov r0, r0, asr #0x7
    orr r0, r0, #0x400
    strh r0, [sp, #0x4]
    mov r0, #0x2
    mov r1, #0x0
    bl SpriteList_Add
    mov r1, r0
    add r0, sp, #0x0
    mov r2, #0x6
    bl MIi_CpuCopy16
    add r5, r5, #0x1
    rsb r6, r6, #0x1
    add r7, r7, #0x800
    cmp r5, #0x2
    blt .L_4a4
.L_588:
    mov r0, #0x1
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word 0xc0604000
