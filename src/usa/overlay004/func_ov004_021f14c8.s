; func_ov004_021f14c8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022093ec
        .extern data_ov004_02293970
        .extern data_ov004_02293974
        .extern func_0208bcf8
        .extern func_ov004_021f0c04
        .extern func_ov004_021f11d8
        .extern func_ov004_021f132c
        .extern func_ov004_021f6fb4
        .extern func_ov004_021f700c
        .extern func_ov004_021feb4c
        .extern func_ov004_021fec14
        .global func_ov004_021f14c8
        .arm
func_ov004_021f14c8:
    stmdb sp!, {r4, r5, r6, lr}
    ldr r0, _LIT0
    mov r1, #0x1d
    ldrh r0, [r0]
    bl func_0208bcf8
    ldr r1, _LIT1
    mov r4, r0
    ldr r0, [r1]
    mov r1, #0x0
    ldr r0, [r0, #0x14]
    bl func_ov004_021fec14
    mov r6, r4
    mov r5, #0x0
.L_34:
    mov r0, r6
    mov r1, r5
    bl func_ov004_021f132c
    add r5, r5, #0x1
    cmp r5, #0x5
    add r6, r6, #0x1
    blt .L_34
    ldr r0, _LIT1
    ldr r1, _LIT2
    mov r2, r4, lsl #0x1
    ldr r3, [r0]
    ldrh r0, [r1, r2]
    ldr r2, [r3, #0x8]
    mov r1, #0x0
    add r0, r2, r0, lsl #0x1
    mov r2, #0x1e
    mov r3, #0x13
    bl func_ov004_021f6fb4
    mov r5, #0x0
.L_80:
    mov r0, r4
    mov r1, r5
    bl func_ov004_021f11d8
    add r5, r5, #0x1
    cmp r5, #0x5
    add r4, r4, #0x1
    blt .L_80
    bl func_ov004_021f700c
    ldr r0, _LIT1
    ldr r0, [r0]
    ldr r0, [r0, #0x14]
    bl func_ov004_021feb4c
    bl func_ov004_021f0c04
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_02293970
_LIT1: .word data_ov004_02293974
_LIT2: .word data_ov004_022093ec
