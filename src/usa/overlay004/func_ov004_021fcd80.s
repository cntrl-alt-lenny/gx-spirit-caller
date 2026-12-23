; func_ov004_021fcd80 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a0c
        .extern func_ov004_021fb698
        .extern func_ov004_021fc04c
        .global func_ov004_021fcd80
        .arm
func_ov004_021fcd80:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fc04c
    cmp r0, #0x1
    addne sp, sp, #0x4
    movne r0, #0x0
    ldmneia sp!, {pc}
    bl func_ov004_021fb698
    ldr r1, _LIT0
    mov r0, #0x1
    ldr r1, [r1]
    strb r0, [r1, #0xa90]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a0c
