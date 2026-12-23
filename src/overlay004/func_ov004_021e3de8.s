; func_ov004_021e3de8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b14
        .extern func_0208fbf8
        .extern func_02092904
        .extern func_ov004_02200aac
        .global func_ov004_021e3de8
        .arm
func_ov004_021e3de8:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    mov r1, #0xc0
    bl func_02092904
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    mov r2, #0xc0
    bl func_0208fbf8
    mov r1, r4
    mov r0, #0x1
    bl func_ov004_02200aac
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293b14
