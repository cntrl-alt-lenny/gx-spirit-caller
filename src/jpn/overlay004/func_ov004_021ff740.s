; func_ov004_021ff740 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a28
        .extern func_0207d3ac
        .extern func_020904f4
        .extern func_0209053c
        .extern func_02093b08
        .global func_ov004_021ff740
        .arm
func_ov004_021ff740:
    stmdb sp!, {r4, r5, r6, lr}
    mov r6, r0
    mov r0, #0x1
    mov r5, r1
    bl func_020904f4
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    mov r1, r6
    mov r2, r5
    bl func_0207d3ac
    movs r5, r0
    bne .L_38
    bl func_02093b08
.L_38:
    mov r0, r4
    bl func_0209053c
    mov r0, r5
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_02293a28
