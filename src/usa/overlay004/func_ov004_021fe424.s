; func_ov004_021fe424 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a14
        .extern func_ov004_021fe76c
        .extern func_ov004_021ff6cc
        .extern func_ov004_02200040
        .global func_ov004_021fe424
        .arm
func_ov004_021fe424:
    stmdb sp!, {r4, r5, r6, lr}
    mov r6, #0x0
    mov r5, r6
    ldr r4, _LIT0
.L_10:
    ldr r0, [r4]
    add r0, r0, r5
    ldr r0, [r0, #0x220]
    bl func_ov004_02200040
    ldr r0, [r4]
    add r0, r0, r5
    ldr r0, [r0, #0x224]
    bl func_ov004_021fe76c
    add r6, r6, #0x1
    cmp r6, #0x2
    add r5, r5, #0x228
    blt .L_10
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_02293a14
