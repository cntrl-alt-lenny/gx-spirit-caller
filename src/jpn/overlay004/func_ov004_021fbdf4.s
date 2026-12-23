; func_ov004_021fbdf4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220b158
        .extern data_ov004_02293a04
        .extern data_ov004_02293a08
        .extern func_ov004_021fbed0
        .extern func_ov004_021fc9b0
        .extern func_ov004_021fc9d0
        .global func_ov004_021fbdf4
        .arm
func_ov004_021fbdf4:
    stmdb sp!, {r4, lr}
    mov r4, r0
    ldrh r0, [r4, #0x2]
    cmp r0, #0x0
    beq .L_24
    bl func_ov004_021fc9b0
    mov r0, #0x9
    bl func_ov004_021fc9d0
    ldmia sp!, {r4, pc}
.L_24:
    ldr r0, _LIT0
    ldr ip, [r0]
    cmp ip, #0x0
    beq .L_48
    ldrh r2, [r4, #0x8]
    ldrh r3, [r4, #0xa]
    ldr r1, _LIT1
    mov r0, #0x8000000
    blx ip
.L_48:
    ldr r0, _LIT2
    ldrh r2, [r4, #0xa]
    ldr r3, [r0]
    ldrh ip, [r4, #0x8]
    ldrh r1, [r3, #0x5e]
    cmp r1, r2
    bls .L_80
    strh r2, [r3, #0x5e]
    sub r1, ip, #0x1
    mov r2, #0x1
    mov r1, r2, lsl r1
    ldr r0, [r0]
    strh r1, [r0, #0x60]
    b .L_98
.L_80:
    cmp r1, r2
    ldreqh r2, [r3, #0x60]
    subeq r0, ip, #0x1
    moveq r1, #0x1
    orreq r0, r2, r1, lsl r0
    streqh r0, [r3, #0x60]
.L_98:
    add r0, ip, #0x1
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    bl func_ov004_021fbed0
    cmp r0, #0x18
    bne .L_bc
    mov r0, #0x7
    bl func_ov004_021fc9d0
    ldmia sp!, {r4, pc}
.L_bc:
    cmp r0, #0x2
    ldmeqia sp!, {r4, pc}
    mov r0, #0x9
    bl func_ov004_021fc9d0
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293a04
_LIT1: .word data_ov004_0220b158
_LIT2: .word data_ov004_02293a08
