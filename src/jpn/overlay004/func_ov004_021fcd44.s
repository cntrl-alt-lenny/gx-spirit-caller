; func_ov004_021fcd44 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a0c
        .extern func_ov004_021fa990
        .extern func_ov004_021faa50
        .global func_ov004_021fcd44
        .arm
func_ov004_021fcd44:
    stmdb sp!, {r4, lr}
    add r0, r0, #0xa
    bl func_ov004_021fa990
    movs r4, r0
    moveq r0, #0x0
    ldmeqia sp!, {r4, pc}
    bl func_ov004_021faa50
    ldr r1, _LIT0
    sub r2, r4, #0x1
    ldr r1, [r1]
    add r1, r1, r2, lsl #0x2
    str r0, [r1, #0xaa0]
    mov r0, #0x1
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293a0c
