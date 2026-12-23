; func_ov004_021ebd2c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293938
        .extern func_ov004_021e2e1c
        .extern func_ov004_021e37f8
        .extern func_ov004_021e7744
        .extern func_ov004_021e815c
        .extern func_ov004_021eb8fc
        .extern func_ov004_021ebc54
        .extern func_ov004_021ebc90
        .extern func_ov004_021f8988
        .global func_ov004_021ebd2c
        .arm
func_ov004_021ebd2c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    bl func_ov004_021e815c
    ldr r0, _LIT1
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021ebc90
    mov r0, #0x1c
    bl func_ov004_021e37f8
    mov r0, #0x0
    bl func_ov004_021e2e1c
    mov r0, #0xb
    bl func_ov004_021f8988
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021eb8fc
_LIT1: .word data_ov004_02293938
_LIT2: .word func_ov004_021ebc54
