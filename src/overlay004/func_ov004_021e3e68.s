; func_ov004_021e3e68 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220a5f0
        .extern data_ov004_02293b14
        .extern func_02094550
        .extern func_ov004_021e3b58
        .extern func_ov004_021e3de8
        .extern func_ov004_021fdd38
        .extern func_ov004_021fdd74
        .extern func_ov004_02200b60
        .global func_ov004_021e3e68
        .arm
func_ov004_021e3e68:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    ldr r0, [r1, r0, lsl #0x2]
    bl func_ov004_021e3b58
    mov r1, #0x0
    mov r2, #0x4
    bl func_ov004_021fdd74
    ldr r1, _LIT1
    mov r4, r0
    ldr r1, [r1]
    mov r2, #0xc0
    bl func_02094550
    mov r0, r4
    bl func_ov004_021fdd38
    mov r0, #0x1
    ldr r1, _LIT2
    mov r2, #0x0
    mov r3, #0x78
    bl func_ov004_02200b60
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_0220a5f0
_LIT1: .word data_ov004_02293b14
_LIT2: .word func_ov004_021e3de8
