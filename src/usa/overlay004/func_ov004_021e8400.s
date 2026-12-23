; func_ov004_021e8400 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022938fc
        .extern func_ov004_021e3b8c
        .extern func_ov004_021e3cb0
        .extern func_ov004_021e7670
        .extern func_ov004_021e7d10
        .extern func_ov004_021e7da0
        .extern func_ov004_021f88b4
        .extern func_ov004_021fe65c
        .extern func_ov004_021feac4
        .extern func_ov004_022007dc
        .global func_ov004_021e8400
        .arm
func_ov004_021e8400:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_022007dc
    mov r0, #0x1
    mov r1, #0x0
    bl func_ov004_022007dc
    mov r0, #0x1
    bl func_ov004_021fe65c
    mov r0, #0x0
    bl func_ov004_021fe65c
    bl func_ov004_021e3cb0
    bl func_ov004_021e3b8c
    ldr r0, _LIT0
    ldr r0, [r0]
    bl func_ov004_021e7d10
    bl func_ov004_021e7da0
    bl func_ov004_021f88b4
    bl func_ov004_021e7670
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022938fc
