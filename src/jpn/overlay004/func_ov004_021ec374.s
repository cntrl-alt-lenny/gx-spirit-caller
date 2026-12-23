; func_ov004_021ec374 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293940
        .extern func_ov004_021e2e1c
        .extern func_ov004_021e3620
        .extern func_ov004_021e37f8
        .extern func_ov004_021e38ac
        .extern func_ov004_021e3c34
        .extern func_ov004_021e7560
        .extern func_ov004_021e7744
        .extern func_ov004_021ec254
        .extern func_ov004_021ec2b0
        .extern func_ov004_021f8988
        .global func_ov004_021ec374
        .arm
func_ov004_021ec374:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    strh r1, [r0]
    bl func_ov004_021ec2b0
    bl func_ov004_021e3c34
    mov r0, #0x36
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3620
    mov r0, #0x2
    bl func_ov004_021e38ac
    mov r0, #0x22
    bl func_ov004_021e37f8
    mov r0, #0x0
    bl func_ov004_021e2e1c
    bl func_ov004_021e7560
    mov r0, #0xb
    bl func_ov004_021f8988
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293940
_LIT1: .word func_ov004_021ec254
