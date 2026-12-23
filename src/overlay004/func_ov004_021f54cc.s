; func_ov004_021f54cc - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022097e8
        .extern data_ov004_02209828
        .extern data_ov004_0220982a
        .extern data_ov004_0220982c
        .extern data_ov004_0220982e
        .extern data_ov004_02293bfc
        .extern func_ov004_021e3690
        .extern func_ov004_021e3bf8
        .extern func_ov004_021e7898
        .extern func_ov004_021f5178
        .extern func_ov004_021ffc50
        .extern func_ov004_021ffd4c
        .extern func_ov004_021ffd70
        .global func_ov004_021f54cc
        .arm
func_ov004_021f54cc:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0x4
    mov r7, #0x0
    mov r6, r7
    ldr r4, _LIT0
    mov r5, #0x1
.L_18:
    mov r0, r5
    bl func_ov004_021e7898
    add r0, r4, r0, lsl #0x5
    add r0, r0, r6
    bl func_ov004_021ffc50
    cmp r0, #0x0
    beq .L_bc
    mov r0, #0x1
    bl func_ov004_021e3690
    ldr r1, _LIT1
    mov r0, #0x1
    strb r7, [r1]
    bl func_ov004_021e7898
    mov r6, r0
    mov r0, #0x1
    bl func_ov004_021e7898
    mov r5, r0
    mov r0, #0x1
    bl func_ov004_021e7898
    mov r4, r0
    mov r0, #0x1
    bl func_ov004_021e7898
    mov r3, r0
    ldr r0, _LIT1
    ldr r1, _LIT2
    ldrsb lr, [r0]
    ldr r0, _LIT3
    add ip, r1, r6, lsl #0x5
    ldr r1, _LIT4
    add r2, r0, r4, lsl #0x5
    ldr r4, _LIT5
    add r1, r1, r5, lsl #0x5
    mov r5, lr, lsl #0x3
    add r3, r4, r3, lsl #0x5
    ldrh r0, [r5, ip]
    ldrh r1, [r5, r1]
    ldrh r2, [r5, r2]
    ldrh r3, [r5, r3]
    bl func_ov004_021e3bf8
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_bc:
    add r7, r7, #0x1
    cmp r7, #0x4
    add r6, r6, #0x8
    bcc .L_18
    mov r0, #0x1
    bl func_ov004_021ffd70
    cmp r0, #0x0
    beq .L_ec
    mov r0, #0x1
    bl func_ov004_021e3690
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_ec:
    mov r0, #0x2
    bl func_ov004_021ffd70
    cmp r0, #0x0
    beq .L_10c
    mov r0, #0x0
    bl func_ov004_021e3690
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_10c:
    mov r0, #0x40
    bl func_ov004_021ffd4c
    cmp r0, #0x0
    beq .L_12c
    mov r0, #0x1
    bl func_ov004_021f5178
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_12c:
    mov r0, #0x80
    bl func_ov004_021ffd4c
    cmp r0, #0x0
    beq .L_14c
    mov r0, #0x3
    bl func_ov004_021f5178
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_14c:
    mov r0, #0x20
    bl func_ov004_021ffd4c
    cmp r0, #0x0
    beq .L_16c
    mov r0, #0x0
    bl func_ov004_021f5178
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_16c:
    mov r0, #0x10
    bl func_ov004_021ffd4c
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, r6, r7, pc}
    mov r0, #0x2
    bl func_ov004_021f5178
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_022097e8
_LIT1: .word data_ov004_02293bfc
_LIT2: .word data_ov004_02209828
_LIT3: .word data_ov004_0220982a
_LIT4: .word data_ov004_0220982c
_LIT5: .word data_ov004_0220982e
