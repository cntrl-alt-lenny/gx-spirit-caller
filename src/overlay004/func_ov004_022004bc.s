; func_ov004_022004bc - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293cb4
        .extern func_ov004_021fe96c
        .extern func_ov004_02200260
        .global func_ov004_022004bc
        .arm
func_ov004_022004bc:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r5, r0
    mov r4, #0x0
    bl func_ov004_02200260
    ldr r0, _LIT0
    ldr r1, [r0]
    add r0, r1, #0x1a0
    cmp r5, r0
    movcs r4, #0x1
    mov r0, #0x1a0
    mla r0, r4, r0, r1
    ldr r0, [r0, #0x19c]
    mov r1, r5
    bl func_ov004_021fe96c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293cb4
