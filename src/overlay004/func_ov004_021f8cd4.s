; func_ov004_021f8cd4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c38
        .extern func_0208fb90
        .extern func_02092904
        .extern func_ov004_021fdd38
        .extern func_ov004_02200aac
        .global func_ov004_021f8cd4
        .arm
func_ov004_021f8cd4:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    mov r1, #0x600
    bl func_02092904
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    mov r2, #0x600
    bl func_0208fb90
    ldr r0, _LIT0
    ldr r0, [r0]
    bl func_ov004_021fdd38
    mov r1, r4
    mov r0, #0x1
    bl func_ov004_02200aac
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293c38
