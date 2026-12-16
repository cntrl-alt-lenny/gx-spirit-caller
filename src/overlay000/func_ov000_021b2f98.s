; func_ov000_021b2f98 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern OS_SPrintf
        .extern data_ov000_021c7328
        .extern data_ov000_021c7340
        .extern data_ov000_021c7348
        .extern func_02006b10
        .global func_ov000_021b2f98
        .arm
func_ov000_021b2f98:
    stmdb sp!, {r3, r4, lr}
    sub sp, sp, #0x4
    and r2, r1, #0xff0000
    and r3, r1, #0xff00
    and ip, r1, #0xff
    ldr r1, _LIT0
    mov r4, r0
    mov r2, r2, asr #0x10
    mov r3, r3, asr #0x8
    str ip, [sp]
    bl OS_SPrintf
    mov r0, r4
    bl func_02006b10
    cmp r0, #0x0
    addne sp, sp, #0x4
    movne r0, #0x1
    ldmneia sp!, {r3, r4, pc}
    ldr r1, _LIT1
    ldr r2, _LIT2
    mov r0, r4
    bl OS_SPrintf
    mov r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {r3, r4, pc}
_LIT0: .word data_ov000_021c7328
_LIT1: .word data_ov000_021c7340
_LIT2: .word data_ov000_021c7348
