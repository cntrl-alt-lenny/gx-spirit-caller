; func_ov000_021b0e18 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern Task_InvokeLocked
        .extern data_ov000_021c758c
        .extern data_ov000_021c75c4
        .global func_ov000_021b0e18
        .arm
func_ov000_021b0e18:
    stmdb sp!, {r4, lr}
    ldr r0, _LIT0
    ldr r4, _LIT1
    ldr r0, [r0, #0x298]
    cmp r0, #0x0
    beq .L_20
    ldr r0, [r4, #0x260]
    bl Task_InvokeLocked
.L_20:
    ldr r0, [r4, #0x25c]
    cmp r0, #0x0
    beq .L_30
    bl Task_InvokeLocked
.L_30:
    ldr r0, [r4, #0x254]
    cmp r0, #0x0
    beq .L_40
    bl Task_InvokeLocked
.L_40:
    ldr r0, [r4, #0x258]
    cmp r0, #0x0
    ldmeqia sp!, {r4, pc}
    bl Task_InvokeLocked
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov000_021c758c
_LIT1: .word data_ov000_021c75c4
