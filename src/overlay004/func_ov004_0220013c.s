; func_ov004_0220013c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293ca8
        .extern data_ov004_02293cac
        .extern func_0209065c
        .extern func_020907b4
        .global func_ov004_0220013c
        .arm
func_ov004_0220013c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r2, _LIT0
    mov r1, #0x0
    ldrh r0, [r2]
    ldr r0, _LIT1
    strh r1, [r2]
    ldr r0, [r0]
    bl func_0209065c
    ldr r1, _LIT2
    mov r0, #0x1
    ldr r1, [r1]
    bl func_020907b4
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word 0x04000208
_LIT1: .word data_ov004_02293cac
_LIT2: .word data_ov004_02293ca8
