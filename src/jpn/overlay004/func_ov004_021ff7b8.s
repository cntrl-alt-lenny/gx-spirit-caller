; func_ov004_021ff7b8 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a28
        .extern func_0207d3f4
        .extern func_02093b08
        .extern func_02094500
        .global func_ov004_021ff7b8
        .arm
func_ov004_021ff7b8:
    stmdb sp!, {r4, lr}
    mov r4, r0
    mov r1, #0x0
    mov r2, #0x40000
    bl func_02094500
    mov r0, r4
    mov r1, #0x40000
    mov r2, #0x0
    bl func_0207d3f4
    ldr r1, _LIT0
    cmp r0, #0x0
    str r0, [r1]
    ldmneia sp!, {r4, pc}
    bl func_02093b08
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293a28
