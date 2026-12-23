; func_ov004_021e8314 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b54
        .extern func_ov004_021fdac0
        .extern func_ov004_02200aac
        .global func_ov004_021e8314
        .arm
func_ov004_021e8314:
    stmdb sp!, {r4, lr}
    mov r4, r0
    bl func_ov004_021fdac0
    cmp r0, #0x0
    ldmeqia sp!, {r4, pc}
    ldr r0, _LIT0
    mov r1, r4
    ldr r0, [r0]
    mov r3, #0x1
    add r2, r0, #0x1e000
    mov r0, #0x0
    strb r3, [r2, #0x2a1]
    bl func_ov004_02200aac
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293b54
