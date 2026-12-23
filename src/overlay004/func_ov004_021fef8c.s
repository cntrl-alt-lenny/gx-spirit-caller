; func_ov004_021fef8c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c84
        .extern func_020807fc
        .global func_ov004_021fef8c
        .arm
func_ov004_021fef8c:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldrh ip, [sp, #0x10]
    str r3, [sp]
    ldr r3, _LIT0
    str ip, [sp, #0x4]
    ldr lr, [r3]
    ldr ip, [sp, #0x14]
    mov r3, #0xc
    mov r4, r1
    mla r1, ip, r3, lr
    mov r3, r2
    mov r2, r4
    bl func_020807fc
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293c84
