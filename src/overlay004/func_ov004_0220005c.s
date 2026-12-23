; func_ov004_0220005c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c94
        .extern func_02099c24
        .extern func_02099c38
        .extern func_0209a000
        .extern func_ov004_021ff92c
        .global func_ov004_0220005c
        .arm
func_ov004_0220005c:
    stmdb sp!, {r4, lr}
    mov r4, #0x4
.L_8:
    bl func_0209a000
    mov r0, r4
    bl func_02099c38
    mov r0, r4
    bl func_02099c24
    cmp r0, #0x0
    bne .L_8
    ldr r0, _LIT0
    bl func_ov004_021ff92c
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293c94
