; func_ov000_021b1444 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021b68ec
        .extern data_ov000_021b69c4
        .extern data_ov000_021b6ac4
        .extern data_ov000_021c7c8c
        .extern data_ov000_021c8c40
        .extern data_ov000_021c9bcc
        .extern func_020b3870
        .global func_ov000_021b1444
        .arm
func_ov000_021b1444:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0xc
    ldr r0, _LIT0
    ldr r7, _LIT1
    ldr r1, [r0, #0xfcc]
    ldr sl, [r0, #0xfa0]
    movs r1, r1, lsr #0x18
    ldr r4, [r0, #0xfa4]
    ldr r9, [r0, #0xfa8]
    ldr r8, _LIT2
    beq .L_50
    add r0, r7, #0x1000
    ldr r2, [r0, #0xf80]
    add sp, sp, #0xc
    mov r1, r2, lsr #0x18
    bic r2, r2, #0xff000000
    sub r1, r1, #0x1
    orr r1, r2, r1, lsl #0x18
    str r1, [r0, #0xf80]
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
.L_50:
    add r0, r7, #0x374
    ldr fp, _LIT3
    add r6, r0, #0x1c00
.L_5c:
    mov r0, #0xc
    mul r0, r9, r0
    add r0, sl, r0
    add r3, sp, #0x0
    ldmia r0, {r0, r1, r2}
    stmia r3, {r0, r1, r2}
    ldr r0, [sp]
    add r9, r9, #0x1
    cmp r0, #0xa
    addls pc, pc, r0, lsl #0x2
    b .L_410
    b .L_b4
    b .L_228
    b .L_c8
    b .L_ec
    b .L_10c
    b .L_12c
    b .L_168
    b .L_1b8
    b .L_200
    b .L_20c
    b .L_214
.L_b4:
    mov r1, r4
    ldr r0, [sp, #0x4]
    add r4, r4, #0x1
    str r0, [r7, r1, lsl #0x2]
    b .L_410
.L_c8:
    mov r0, r4
    ldr r2, [sp, #0x8]
    ldr r1, [sp, #0x4]
    add r4, r4, #0x1
    ldr r1, [r8, r1, lsl #0x2]
    add r1, r2, r1
    ldr r1, [r7, r1, lsl #0x2]
    str r1, [r7, r0, lsl #0x2]
    b .L_410
.L_ec:
    sub r4, r4, #0x1
    ldr r2, [r7, r4, lsl #0x2]
    ldr r1, [sp, #0x8]
    ldr r0, [sp, #0x4]
    ldr r0, [r8, r0, lsl #0x2]
    add r0, r1, r0
    str r2, [r7, r0, lsl #0x2]
    b .L_410
.L_10c:
    ldr r1, [sp, #0x4]
    add r0, r7, r4, lsl #0x2
    add r2, r1, #0x1
    ldr r1, [r8, r2, lsl #0x2]
    stmia r0, {r1, r9}
    str r4, [r8, r2, lsl #0x2]
    ldr r9, [sp, #0x8]
    b .L_410
.L_12c:
    ldr r0, [sp, #0x8]
    ldr r1, [fp, r0, lsl #0x2]
    cmp r1, #0x0
    beq .L_410
    ldr r5, _LIT4
    add r6, r0, r0, lsl #0x6
    ldr r0, [r5, r6, lsl #0x2]
    sub r0, r4, r0
    add r0, r7, r0, lsl #0x2
    blx r1
    cmp r0, #0x0
    ldrne r0, [r5, r6, lsl #0x2]
    subeq r9, r9, #0x1
    subne r4, r4, r0
    b .L_418
.L_168:
    ldr r0, [sp, #0x8]
    ldr r1, [fp, r0, lsl #0x2]
    cmp r1, #0x0
    beq .L_1a8
    add r2, r0, r0, lsl #0x6
    ldr r0, _LIT5
    add r5, r0, r2, lsl #0x2
    ldr r0, [r5, #0x100]
    sub r0, r4, r0
    add r0, r7, r0, lsl #0x2
    blx r1
    ldr r1, [r5, #0x100]
    sub r1, r4, r1
    str r0, [r7, r1, lsl #0x2]
    add r4, r1, #0x1
    b .L_410
.L_1a8:
    mov r0, #0x0
    str r0, [r7, r4, lsl #0x2]
    add r4, r4, #0x1
    b .L_410
.L_1b8:
    add r0, r7, r4, lsl #0x2
    ldr r0, [r0, #-0x4]
    ldr r4, [sp, #0x4]
    ldr r1, [sp, #0x8]
    ldr r2, [r8, r4, lsl #0x2]
    sub r1, r2, r1
    ldr r3, [r7, r2, lsl #0x2]
    add r2, r7, r2, lsl #0x2
    str r3, [r8, r4, lsl #0x2]
    ldr r9, [r2, #0x4]
    add r4, r1, #0x1
    str r0, [r7, r1, lsl #0x2]
    cmp r9, #0x0
    bne .L_410
    ldr r0, [r6]
    orr r0, r0, #0x80000
    str r0, [r6]
    b .L_410
.L_200:
    ldr r0, [sp, #0x4]
    add r4, r4, r0
    b .L_410
.L_20c:
    ldr r9, [sp, #0x4]
    b .L_410
.L_214:
    sub r4, r4, #0x1
    ldr r0, [r7, r4, lsl #0x2]
    cmp r0, #0x0
    ldreq r9, [sp, #0x4]
    b .L_410
.L_228:
    ldr r0, [sp, #0x4]
    cmp r0, #0x10
    addls pc, pc, r0, lsl #0x2
    b .L_418
    b .L_27c
    b .L_290
    b .L_2ac
    b .L_2c8
    b .L_2e4
    b .L_300
    b .L_314
    b .L_33c
    b .L_364
    b .L_38c
    b .L_3b4
    b .L_3dc
    b .L_410
    b .L_410
    b .L_418
    b .L_404
    b .L_40c
.L_27c:
    add r1, r7, r4, lsl #0x2
    ldr r0, [r1, #-0x4]
    rsb r0, r0, #0x0
    str r0, [r1, #-0x4]
    b .L_410
.L_290:
    sub r4, r4, #0x1
    add r2, r7, r4, lsl #0x2
    ldr r1, [r2, #-0x4]
    ldr r0, [r7, r4, lsl #0x2]
    add r0, r1, r0
    str r0, [r2, #-0x4]
    b .L_410
.L_2ac:
    sub r4, r4, #0x1
    add r2, r7, r4, lsl #0x2
    ldr r1, [r2, #-0x4]
    ldr r0, [r7, r4, lsl #0x2]
    sub r0, r1, r0
    str r0, [r2, #-0x4]
    b .L_410
.L_2c8:
    sub r4, r4, #0x1
    add r2, r7, r4, lsl #0x2
    ldr r1, [r2, #-0x4]
    ldr r0, [r7, r4, lsl #0x2]
    mul r0, r1, r0
    str r0, [r2, #-0x4]
    b .L_410
.L_2e4:
    sub r4, r4, #0x1
    add r5, r7, r4, lsl #0x2
    ldr r0, [r5, #-0x4]
    ldr r1, [r7, r4, lsl #0x2]
    bl func_020b3870
    str r0, [r5, #-0x4]
    b .L_410
.L_300:
    add r1, r7, r4, lsl #0x2
    ldr r0, [r1, #-0x4]
    and r0, r0, #0x1
    str r0, [r1, #-0x4]
    b .L_410
.L_314:
    sub r4, r4, #0x1
    add r0, r7, r4, lsl #0x2
    ldr r1, [r0, #-0x4]
    ldr r0, [r7, r4, lsl #0x2]
    cmp r1, r0
    moveq r1, #0x1
    movne r1, #0x0
    add r0, r7, r4, lsl #0x2
    str r1, [r0, #-0x4]
    b .L_410
.L_33c:
    sub r4, r4, #0x1
    add r0, r7, r4, lsl #0x2
    ldr r1, [r0, #-0x4]
    ldr r0, [r7, r4, lsl #0x2]
    cmp r1, r0
    movlt r1, #0x1
    movge r1, #0x0
    add r0, r7, r4, lsl #0x2
    str r1, [r0, #-0x4]
    b .L_410
.L_364:
    sub r4, r4, #0x1
    add r0, r7, r4, lsl #0x2
    ldr r1, [r0, #-0x4]
    ldr r0, [r7, r4, lsl #0x2]
    cmp r1, r0
    movgt r1, #0x1
    movle r1, #0x0
    add r0, r7, r4, lsl #0x2
    str r1, [r0, #-0x4]
    b .L_410
.L_38c:
    sub r4, r4, #0x1
    add r0, r7, r4, lsl #0x2
    ldr r1, [r0, #-0x4]
    ldr r0, [r7, r4, lsl #0x2]
    cmp r1, r0
    movne r1, #0x1
    moveq r1, #0x0
    add r0, r7, r4, lsl #0x2
    str r1, [r0, #-0x4]
    b .L_410
.L_3b4:
    sub r4, r4, #0x1
    add r0, r7, r4, lsl #0x2
    ldr r1, [r0, #-0x4]
    ldr r0, [r7, r4, lsl #0x2]
    cmp r1, r0
    movle r1, #0x1
    movgt r1, #0x0
    add r0, r7, r4, lsl #0x2
    str r1, [r0, #-0x4]
    b .L_410
.L_3dc:
    sub r4, r4, #0x1
    add r0, r7, r4, lsl #0x2
    ldr r1, [r0, #-0x4]
    ldr r0, [r7, r4, lsl #0x2]
    cmp r1, r0
    movge r1, #0x1
    movlt r1, #0x0
    add r0, r7, r4, lsl #0x2
    str r1, [r0, #-0x4]
    b .L_410
.L_404:
    sub r4, r4, #0x1
    b .L_418
.L_40c:
    sub r4, r4, #0x1
.L_410:
    cmp r9, #0x0
    bne .L_5c
.L_418:
    add r0, r7, #0x1000
    str r4, [r0, #0xf58]
    str r9, [r0, #0xf5c]
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov000_021c8c40
_LIT1: .word data_ov000_021c7c8c
_LIT2: .word data_ov000_021c9bcc
_LIT3: .word data_ov000_021b68ec
_LIT4: .word data_ov000_021b6ac4
_LIT5: .word data_ov000_021b69c4
