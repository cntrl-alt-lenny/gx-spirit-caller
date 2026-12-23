; func_ov004_021f3a34 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293984
        .extern func_ov004_021e2e1c
        .extern func_ov004_021e3620
        .extern func_ov004_021e37f8
        .extern func_ov004_021e38ac
        .extern func_ov004_021e3c34
        .extern func_ov004_021e7744
        .extern func_ov004_021f3914
        .extern func_ov004_021f3970
        .extern func_ov004_021f8988
        .global func_ov004_021f3a34
        .arm
func_ov004_021f3a34:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f3970
    bl func_ov004_021e3c34
    mov r0, #0x37
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3620
    mov r0, #0x2
    bl func_ov004_021e38ac
    mov r0, #0x24
    bl func_ov004_021e37f8
    mov r0, #0x0
    bl func_ov004_021e2e1c
    mov r0, #0xb
    bl func_ov004_021f8988
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293984
_LIT1: .word func_ov004_021f3914
