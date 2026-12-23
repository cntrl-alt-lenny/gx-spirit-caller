; func_ov004_021fe224 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a14
        .extern func_ov004_021fe70c
        .extern func_ov004_02200000
        .global func_ov004_021fe224
        .arm
func_ov004_021fe224:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r5, r0
    ldrb r0, [r5, #0xc]
    mov r4, #0x0
    mov r2, r4
    cmp r0, #0x0
    ldr r3, [r5, #0x8]
    ble .L_4c
    ldr r0, _LIT0
.L_28:
    ldr r1, [r3]
    add r2, r2, #0x1
    and r1, r1, r0
    orr r1, r1, #0x200
    str r1, [r3]
    ldrb r1, [r5, #0xc]
    add r3, r3, #0x8
    cmp r2, r1
    blt .L_28
.L_4c:
    mov r0, r5
    bl func_ov004_02200000
    ldr r0, _LIT1
    ldr r1, [r0]
    add r0, r1, #0x228
    cmp r5, r0
    movcs r4, #0x1
    mov r0, #0x228
    mla r0, r4, r0, r1
    ldr r0, [r0, #0x224]
    mov r1, r5
    bl func_ov004_021fe70c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word 0xc1fffcff
_LIT1: .word data_ov004_02293a14
