; func_ov004_021f2478 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bc4
        .extern data_ov004_02293bcc
        .extern data_ov004_02293bd0
        .extern func_ov004_021e78e0
        .extern func_ov004_021f8b00
        .global func_ov004_021f2478
        .arm
func_ov004_021f2478:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f8b00
    add r1, sp, #0x0
    mov r0, #0x0
    bl func_ov004_021e78e0
    ldr r0, [sp]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r2, _LIT0
    mov r3, #0x0
    ldr r1, _LIT1
    ldr r0, _LIT2
    strh r3, [r2]
    strb r3, [r1]
    strb r3, [r0]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bd0
_LIT1: .word data_ov004_02293bc4
_LIT2: .word data_ov004_02293bcc
