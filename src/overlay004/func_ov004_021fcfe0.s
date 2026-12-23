; func_ov004_021fcfe0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c6c
        .extern func_ov004_021fb8f8
        .extern func_ov004_021fc2ac
        .global func_ov004_021fcfe0
        .arm
func_ov004_021fcfe0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fc2ac
    cmp r0, #0x1
    addne sp, sp, #0x4
    movne r0, #0x0
    ldmneia sp!, {pc}
    bl func_ov004_021fb8f8
    ldr r1, _LIT0
    mov r0, #0x1
    ldr r1, [r1]
    strb r0, [r1, #0xa90]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c6c
