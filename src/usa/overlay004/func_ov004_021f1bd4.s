; func_ov004_021f1bd4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293974
        .extern func_ov004_021f14c8
        .extern func_ov004_021f8878
        .extern func_ov004_021f88a0
        .global func_ov004_021f1bd4
        .arm
func_ov004_021f1bd4:
    stmdb sp!, {r4, lr}
    mov r4, r0
    bl func_ov004_021f88a0
    ldrb r0, [r0, #0xf6]
    cmp r0, r4
    ldmeqia sp!, {r4, pc}
    ldr r1, _LIT0
    mov r0, r4
    ldr r1, [r1]
    strb r4, [r1, #0x43]
    bl func_ov004_021f8878
    bl func_ov004_021f14c8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293974
