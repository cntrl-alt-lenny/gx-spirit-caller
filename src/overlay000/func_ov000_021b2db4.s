; func_ov000_021b2db4 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_020bef80
        .extern data_ov000_021c7c8c
        .extern data_ov000_021c8c8c
        .extern func_ov000_021ab5ac
        .extern func_ov000_021ab688
        .global func_ov000_021b2db4
        .arm
func_ov000_021b2db4:
    stmdb sp!, {r4, r5, r6, lr}
    ldr r0, _LIT0
    ldr r4, _LIT1
    ldr r0, [r0, #0xf7c]
    mov r0, r0, lsl #0x18
    movs r0, r0, lsr #0x18
    beq .L_198
    add r0, r4, #0x1000
    ldr r1, [r0, #0xf7c]
    ldr r0, [r0, #0xf78]
    mov r1, r1, lsl #0x18
    mov r0, r0, lsr #0x18
    rsbs r5, r0, r1, lsr #0x18
    add lr, r4, #0x1000
    ldr r1, [lr, #0xf7c]
    movmi r5, #0x0
    mov r0, r1, lsl #0x17
    movs r0, r0, lsr #0x1f
    beq .L_58
    cmp r0, #0x1
    beq .L_ec
    b .L_180
.L_58:
    rsb r6, r5, #0xff
    mov r2, r6, lsl #0xe
    ldr r3, _LIT2
    mov r0, r2, lsr #0x1f
    smull r2, ip, r3, r2
    add ip, ip, r6, lsl #0xe
    add ip, r0, ip, asr #0x7
    mov r2, ip, asr #0x4
    ldr r0, [lr, #0xf78]
    ldr r6, [lr, #0xf74]
    mov r3, r0, lsl #0x18
    mov r0, r1, lsl #0x15
    mov r0, r0, lsr #0x1e
    ldr r1, _LIT3
    mov r2, r2, lsl #0x2
    ldrsh r1, [r1, r2]
    mov r6, r6, lsl #0x1
    mov r2, r3, asr #0x18
    sub r2, r2, r6, asr #0x18
    mul r1, r2, r1
    mov r1, r1, asr #0xc
    tst r0, #0x2
    add r6, r1, r6, asr #0x18
    beq .L_c4
    mov r1, r6
    mov r0, #0x1
    bl func_ov000_021ab5ac
.L_c4:
    add r0, r4, #0x1000
    ldr r0, [r0, #0xf7c]
    mov r0, r0, lsl #0x15
    mov r0, r0, lsr #0x1e
    tst r0, #0x1
    beq .L_180
    mov r1, r6
    mov r0, #0x0
    bl func_ov000_021ab5ac
    b .L_180
.L_ec:
    rsb r6, r5, #0xff
    mov r3, r6, lsl #0xe
    ldr ip, _LIT2
    mov r2, r3, lsr #0x1f
    ldr r0, [lr, #0xf78]
    smull r3, lr, ip, r3
    add lr, lr, r6, lsl #0xe
    add lr, r2, lr, asr #0x7
    mov r3, lr, asr #0x4
    mov r6, r0, lsl #0x8
    mov r1, r1, lsl #0x15
    mov r1, r1, lsr #0x1e
    ldr r2, _LIT3
    mov r3, r3, lsl #0x2
    ldrsh r2, [r2, r3]
    mov r3, r0, lsl #0x10
    mov r0, r6, asr #0x18
    sub r0, r0, r3, asr #0x18
    mul r2, r0, r2
    mov r0, r2, asr #0xc
    tst r1, #0x2
    add r6, r0, r3, asr #0x18
    beq .L_158
    mov r1, r6
    rsb r2, r6, #0x10
    mov r0, #0x1
    bl func_ov000_021ab688
.L_158:
    add r0, r4, #0x1000
    ldr r0, [r0, #0xf7c]
    mov r0, r0, lsl #0x15
    mov r0, r0, lsr #0x1e
    tst r0, #0x1
    beq .L_180
    mov r1, r6
    rsb r2, r6, #0x10
    mov r0, #0x0
    bl func_ov000_021ab688
.L_180:
    add r0, r4, #0x1000
    ldr r2, [r0, #0xf7c]
    and r1, r5, #0xff
    bic r2, r2, #0xff
    orr r1, r2, r1
    str r1, [r0, #0xf7c]
.L_198:
    mov r0, #0x1
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov000_021c8c8c
_LIT1: .word data_ov000_021c7c8c
_LIT2: .word 0x80808081
_LIT3: .word data_020bef80
