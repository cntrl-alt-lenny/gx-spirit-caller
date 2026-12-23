; func_ov004_021fec64 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a24
        .extern func_0207ffd0
        .extern func_0208002c
        .extern func_ov004_021fed2c
        .global func_ov004_021fec64
        .arm
func_ov004_021fec64:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0xc
    ldr r7, [sp, #0x34]
    mov r9, r1
    ldrh r1, [r7]
    ldr r8, [sp, #0x30]
    ldr r6, [sp, #0x38]
    mov sl, r0
    mov fp, r2
    str r3, [sp, #0x8]
    cmp r1, #0x0
    addeq sp, sp, #0xc
    ldmeqia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
    mov r0, #0xc
    mul r4, r6, r0
.L_3c:
    ldr r0, _LIT0
    ldr r0, [r0]
    add r5, r0, r4
    mov r0, r5
    bl func_0208002c
    mov r1, r0
    ldr r0, _LIT1
    cmp r1, r0
    ldreq r0, [r5]
    ldreqh r1, [r0, #0x2]
    mov r0, r5
    bl func_0207ffd0
    ldrh r1, [r5, #0x8]
    ldrh r2, [r7]
    ldr r3, [sp, #0x8]
    cmp r1, #0x0
    ldrnesb r1, [r0]
    ldrneb r0, [r0, #0x1]
    addne r0, r1, r0
    ldreqsb r0, [r0, #0x2]
    sub r1, r8, r0
    str r2, [sp]
    mov r0, sl
    mov r2, fp
    add r1, r9, r1, asr #0x1
    str r6, [sp, #0x4]
    bl func_ov004_021fed2c
    ldrh r1, [r7, #0x2]!
    add r9, r9, r8
    cmp r1, #0x0
    bne .L_3c
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_02293a24
_LIT1: .word 0x0000ffff
