; func_ov004_021e50cc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938bc
        .extern func_ov004_021e48d8
        .extern func_ov004_021f8988
        .global func_ov004_021e50cc
        .arm
func_ov004_021e50cc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x11d]
    cmp r0, #0x2
    moveq r0, #0x0
    movne r0, #0x2
    bl func_ov004_021e48d8
    mov r0, #0x1
    bl func_ov004_021f8988
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022938bc
