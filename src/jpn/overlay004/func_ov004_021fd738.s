; func_ov004_021fd738 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a0c
        .extern func_ov004_021fb0a4
        .global func_ov004_021fd738
        .arm
func_ov004_021fd738:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrb r0, [r1, #0xa90]
    cmp r0, #0x5
    addne sp, sp, #0x4
    movne r0, #0x0
    ldmneia sp!, {pc}
    mov r0, #0x6
    strb r0, [r1, #0xa90]
    bl func_ov004_021fb0a4
    mov r0, #0x1
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a0c
