; func_ov000_021b30dc - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern OS_SPrintf
        .extern data_ov000_021be6dc
        .extern data_ov000_021c7380
        .extern func_02006b10
        .extern func_ov000_021b3030
        .global func_ov000_021b30dc
        .arm
func_ov000_021b30dc:
    stmdb sp!, {r3, r4, lr}
    sub sp, sp, #0x4
    ldr ip, [sp, #0x10]
    mov r4, r0
    cmp ip, #0x5
    blt .L_3c
    ldr r1, _LIT0
    mov r2, r3
    ldr r3, [r1, ip, lsl #0x2]
    ldr r1, _LIT1
    bl OS_SPrintf
    mov r0, r4
    bl func_02006b10
    add sp, sp, #0x4
    ldmia sp!, {r3, r4, pc}
.L_3c:
    str ip, [sp]
    bl func_ov000_021b3030
    add sp, sp, #0x4
    ldmia sp!, {r3, r4, pc}
_LIT0: .word data_ov000_021be6dc
_LIT1: .word data_ov000_021c7380
