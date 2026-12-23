; func_ov004_021e5050 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b1c
        .extern func_ov004_021e4a10
        .global func_ov004_021e5050
        .arm
func_ov004_021e5050:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, r0
    ldr r1, [r1]
    add r1, r1, #0x100
    ldrsb r1, [r1, #0x1f]
    cmp r4, r1
    ldmeqia sp!, {r4, pc}
    mov r1, #0x1
    bl func_ov004_021e4a10
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    add r0, r0, #0x100
    ldrsb r0, [r0, #0x1f]
    bl func_ov004_021e4a10
    ldr r0, _LIT0
    ldr r0, [r0]
    strb r4, [r0, #0x11f]
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293b1c
