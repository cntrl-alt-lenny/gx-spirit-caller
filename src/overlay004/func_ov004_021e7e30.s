; func_ov004_021e7e30 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b30
        .extern data_ov004_02293b34
        .extern data_ov004_02293b3c
        .extern func_02093820
        .extern func_ov004_021e7958
        .extern func_ov004_021e7968
        .extern func_ov004_021e79c0
        .extern func_ov004_021e7cdc
        .extern func_ov004_021e7dac
        .extern func_ov004_021e87ac
        .extern func_ov004_021f8c3c
        .extern func_ov004_021ffa58
        .extern func_ov004_02200044
        .extern func_ov004_0220077c
        .extern func_ov004_02200b7c
        .global func_ov004_021e7e30
        .arm
func_ov004_021e7e30:
    stmdb sp!, {r4, r5, r6, lr}
    ldr r3, _LIT0
    str r0, [r3]
    mov r0, r1
    mov r1, r2
    bl func_ov004_021e7dac
    cmp r0, #0x0
    mvneq r0, #0x0
    ldmeqia sp!, {r4, r5, r6, pc}
    ldr r0, _LIT1
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021e7cdc
    bl func_ov004_021e79c0
    bl func_ov004_021f8c3c
    ldr r0, _LIT2
    bl func_ov004_021e7958
    ldr r5, _LIT3
    ldr r4, _LIT1
    mov r6, #0x0
.L_50:
    bl func_ov004_02200044
    ldr r0, [r5]
    blx r0
    mov r0, r6
    bl func_ov004_02200b7c
    bl func_ov004_021ffa58
    bl func_ov004_0220077c
    bl func_02093820
    ldrb r0, [r4]
    cmp r0, #0x0
    beq .L_50
    bl func_ov004_021e7968
    mov r0, #0x0
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_02293b34
_LIT1: .word data_ov004_02293b30
_LIT2: .word func_ov004_021e87ac
_LIT3: .word data_ov004_02293b3c
