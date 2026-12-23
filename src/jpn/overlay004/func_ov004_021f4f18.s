; func_ov004_021f4f18 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02209568
        .extern data_ov004_022095c8
        .extern data_ov004_022095ca
        .extern data_ov004_022095cc
        .extern data_ov004_022095ce
        .extern data_ov004_02293998
        .extern data_ov004_0229399c
        .extern func_ov004_021e39e4
        .extern func_ov004_021e7684
        .extern func_ov004_021f8988
        .global func_ov004_021f4f18
        .arm
func_ov004_021f4f18:
    stmdb sp!, {r4, r5, r6, lr}
    ldr r1, _LIT0
    mov r5, r0
    mov r0, #0x1
    ldrsb r4, [r1]
    bl func_ov004_021e7684
    ldr r2, _LIT1
    mvn r1, #0x0
    add r0, r2, r0, lsl #0x4
    add r0, r0, r4, lsl #0x2
    ldrsb r2, [r5, r0]
    cmp r2, r1
    ldmeqia sp!, {r4, r5, r6, pc}
    cmp r2, #0x0
    ldreq r0, _LIT2
    streqb r4, [r0]
    mvn r0, #0x1
    cmp r2, r0
    ldreq r1, _LIT2
    ldreq r0, _LIT0
    ldreqsb r1, [r1]
    streqb r1, [r0]
    ldrne r0, _LIT0
    strneb r2, [r0]
    mov r0, #0x8
    bl func_ov004_021f8988
    mov r0, #0x1
    bl func_ov004_021e7684
    mov r6, r0
    mov r0, #0x1
    bl func_ov004_021e7684
    mov r5, r0
    mov r0, #0x1
    bl func_ov004_021e7684
    mov r4, r0
    mov r0, #0x1
    bl func_ov004_021e7684
    mov r3, r0
    ldr r0, _LIT0
    ldr r1, _LIT3
    ldrsb lr, [r0]
    ldr r0, _LIT4
    add ip, r1, r6, lsl #0x5
    ldr r1, _LIT5
    add r2, r0, r4, lsl #0x5
    ldr r4, _LIT6
    add r1, r1, r5, lsl #0x5
    mov r5, lr, lsl #0x3
    add r3, r4, r3, lsl #0x5
    ldrh r0, [r5, ip]
    ldrh r1, [r5, r1]
    ldrh r2, [r5, r2]
    ldrh r3, [r5, r3]
    bl func_ov004_021e39e4
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_0229399c
_LIT1: .word data_ov004_02209568
_LIT2: .word data_ov004_02293998
_LIT3: .word data_ov004_022095c8
_LIT4: .word data_ov004_022095ca
_LIT5: .word data_ov004_022095cc
_LIT6: .word data_ov004_022095ce
