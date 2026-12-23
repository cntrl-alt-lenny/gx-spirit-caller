; func_ov004_021e8100 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022938f4
        .extern func_ov004_021fd860
        .extern func_ov004_0220084c
        .global func_ov004_021e8100
        .arm
func_ov004_021e8100:
    stmdb sp!, {r4, lr}
    mov r4, r0
    bl func_ov004_021fd860
    cmp r0, #0x0
    ldmeqia sp!, {r4, pc}
    ldr r0, _LIT0
    mov r1, r4
    ldr r0, [r0]
    mov r3, #0x1
    add r2, r0, #0x1e000
    mov r0, #0x0
    strb r3, [r2, #0x2a1]
    bl func_ov004_0220084c
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022938f4
