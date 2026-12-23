; func_ov004_021ffa18 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c88
        .extern func_0207d4dc
        .extern func_02093bfc
        .extern func_020945f4
        .global func_ov004_021ffa18
        .arm
func_ov004_021ffa18:
    stmdb sp!, {r4, lr}
    mov r4, r0
    mov r1, #0x0
    mov r2, #0x40000
    bl func_020945f4
    mov r0, r4
    mov r1, #0x40000
    mov r2, #0x0
    bl func_0207d4dc
    ldr r1, _LIT0
    cmp r0, #0x0
    str r0, [r1]
    ldmneia sp!, {r4, pc}
    bl func_02093bfc
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293c88
