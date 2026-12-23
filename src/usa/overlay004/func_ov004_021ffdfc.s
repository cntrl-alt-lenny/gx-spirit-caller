; func_ov004_021ffdfc - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a34
        .extern func_02099b30
        .extern func_02099b44
        .extern func_02099f0c
        .extern func_ov004_021ff6cc
        .global func_ov004_021ffdfc
        .arm
func_ov004_021ffdfc:
    stmdb sp!, {r4, lr}
    mov r4, #0x4
.L_8:
    bl func_02099f0c
    mov r0, r4
    bl func_02099b44
    mov r0, r4
    bl func_02099b30
    cmp r0, #0x0
    bne .L_8
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293a34
