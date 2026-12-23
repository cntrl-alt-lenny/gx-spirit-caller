; func_ov004_021e6748 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938c0
        .extern func_ov004_021e6218
        .global func_ov004_021e6748
        .arm
func_ov004_021e6748:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, r0
    ldr r1, [r1]
    ldrsb r1, [r1, #0x62]
    cmp r4, r1
    ldmeqia sp!, {r4, pc}
    mov r1, #0x1
    bl func_ov004_021e6218
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    ldrsb r0, [r0, #0x62]
    bl func_ov004_021e6218
    ldr r0, _LIT0
    ldr r0, [r0]
    strb r4, [r0, #0x62]
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022938c0
