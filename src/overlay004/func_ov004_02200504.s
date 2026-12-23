; func_ov004_02200504 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293cb4
        .extern func_020905dc
        .extern func_02090624
        .extern func_02093bfc
        .extern func_ov004_021fe914
        .extern func_ov004_02200224
        .global func_ov004_02200504
        .arm
func_ov004_02200504:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, lr}
    mov r6, r0
    mov r0, #0x1a0
    mul r7, r6, r0
    ldr r0, _LIT0
    mov r4, r1
    ldr r0, [r0]
    mov sl, r2
    add r0, r0, r7
    ldr r0, [r0, #0x19c]
    mov r5, r3
    bl func_ov004_021fe914
    add r1, r4, #0x3
    bic r1, r1, #0x3
    mov r4, r0
    mov r8, r1, asr #0x2
    mov r0, #0x1
    strh r8, [r4, #0xa]
    bl func_020905dc
    mov r9, r0
    cmp sl, #0x0
    beq .L_dc
    ldr r1, _LIT0
    mov r0, #0x1a0
    ldr r1, [r1]
    mla r0, r6, r0, r1
    add r6, r0, #0x180
    add r0, r0, #0x18c
    cmp r6, r0
    beq .L_bc
    add r0, r1, r7
    add r1, r0, #0x18c
.L_80:
    ldr r0, [r6, #0x4]
    ldrh sl, [r6, #0x8]
    ldrh r3, [r6, #0xa]
    ldrh r2, [r0, #0x8]
    add sl, sl, r3
    add r3, sl, r8
    cmp r3, r2
    bgt .L_b0
    mov r1, r4
    strh sl, [r4, #0x8]
    bl func_ov004_02200224
    b .L_bc
.L_b0:
    mov r6, r0
    cmp r0, r1
    bne .L_80
.L_bc:
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, r7
    add r0, r0, #0x18c
    cmp r6, r0
    bne .L_160
    bl func_02093bfc
    b .L_160
.L_dc:
    ldr r1, _LIT0
    mov r0, #0x1a0
    ldr r1, [r1]
    mla r0, r6, r0, r1
    add r6, r0, #0x18c
    add r0, r0, #0x180
    cmp r6, r0
    beq .L_144
    add r0, r1, r7
    add r0, r0, #0x180
.L_104:
    ldr sl, [r6]
    ldrh r3, [r6, #0x8]
    ldrh r2, [sl, #0x8]
    ldrh r1, [sl, #0xa]
    sub r3, r3, r8
    add r1, r2, r1
    cmp r3, r1
    blt .L_138
    mov r0, r6
    mov r1, r4
    strh r3, [r4, #0x8]
    bl func_ov004_02200224
    b .L_144
.L_138:
    mov r6, sl
    cmp sl, r0
    bne .L_104
.L_144:
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, r7
    add r0, r0, #0x180
    cmp r6, r0
    bne .L_160
    bl func_02093bfc
.L_160:
    ldrh r1, [r4, #0x8]
    mov r0, r9
    str r1, [r5]
    bl func_02090624
    mov r0, r4
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
_LIT0: .word data_ov004_02293cb4
