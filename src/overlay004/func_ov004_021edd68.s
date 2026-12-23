; func_ov004_021edd68 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bb0
        .extern data_ov004_02293bb4
        .extern func_0208bde0
        .extern func_ov004_021f7954
        .global func_ov004_021edd68
        .arm
func_ov004_021edd68:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldr r2, _LIT0
    mov r1, #0x1c
    ldr ip, [r2]
    mov r0, #0x0
    ldrb r3, [ip, #0x51]
    sub r3, r3, #0x4
    mul r1, r3, r1
    strh r1, [ip, #0x40]
    ldr r2, [r2]
    ldrb r1, [r2, #0x51]
    cmp r1, #0x4
    movls r4, r0
    strlsb r0, [r2, #0x53]
    bls .L_5c
    cmp r1, #0x8
    movls r1, #0x1f
    strlsb r1, [r2, #0x53]
    movls r4, #0x1
    movhi r1, #0x37
    strhib r1, [r2, #0x53]
    movhi r4, #0x2
.L_5c:
    cmp r4, #0x0
    beq .L_84
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldr r1, [r1]
    ldrh r2, [r0]
    ldrb r0, [r1, #0x53]
    ldrh r1, [r1, #0x40]
    mul r0, r2, r0
    bl func_0208bde0
.L_84:
    str r0, [sp]
    mov r0, r4
    mov r1, #0x55
    mov r2, #0xec
    mov r3, #0x3f
    bl func_ov004_021f7954
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293bb4
_LIT1: .word data_ov004_02293bb0
