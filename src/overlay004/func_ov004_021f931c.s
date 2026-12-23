; func_ov004_021f931c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022098fc
        .extern data_ov004_02293c3c
        .extern func_ov004_021f92ec
        .extern func_ov004_021fe178
        .extern func_ov004_021fe224
        .extern func_ov004_02200acc
        .global func_ov004_021f931c
        .arm
func_ov004_021f931c:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    add r2, sp, #0x0
    ldr r0, [r0, #0x10]
    add r3, sp, #0x4
    mov r1, #0x0
    bl func_ov004_021fe178
    ldr r1, _LIT1
    ldr r0, [sp]
    ldrh ip, [r1, #0x10]
    add r2, r0, #0x8
    str r2, [sp]
    cmp r2, ip
    blt .L_4c
    cmp r2, #0x100
    ble .L_70
.L_4c:
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldr r1, [r1]
    ldrh r3, [r0, #0x12]
    ldr r0, [r1, #0x10]
    mvn r1, #0x0
    bl func_ov004_021fe224
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_70:
    ldr r0, _LIT0
    str ip, [sp]
    ldr r0, [r0]
    ldrh r3, [r1, #0x12]
    ldr r0, [r0, #0x10]
    mov r2, ip
    mvn r1, #0x0
    bl func_ov004_021fe224
    ldr r1, _LIT2
    mov r0, r4
    bl func_ov004_02200acc
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293c3c
_LIT1: .word data_ov004_022098fc
_LIT2: .word func_ov004_021f92ec
