; func_ov004_021f6e8c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939c0
        .extern func_020943b0
        .extern func_ov004_0220084c
        .global func_ov004_021f6e8c
        .arm
func_ov004_021f6e8c:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    mov r1, #0x5000000
    mov r2, #0x200
    bl func_020943b0
    mov r1, r4
    mov r0, #0x1
    bl func_ov004_0220084c
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022939c0
