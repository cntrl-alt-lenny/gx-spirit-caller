; func_ov004_021f8a74 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939d8
        .extern func_0208faa8
        .extern func_0209281c
        .extern func_ov004_021fdad8
        .extern func_ov004_0220084c
        .global func_ov004_021f8a74
        .arm
func_ov004_021f8a74:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    mov r1, #0x600
    bl func_0209281c
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    mov r2, #0x600
    bl func_0208faa8
    ldr r0, _LIT0
    ldr r0, [r0]
    bl func_ov004_021fdad8
    mov r1, r4
    mov r0, #0x1
    bl func_ov004_0220084c
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022939d8
