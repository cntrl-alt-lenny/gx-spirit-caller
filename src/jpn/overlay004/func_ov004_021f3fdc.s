; func_ov004_021f3fdc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293988
        .extern data_ov004_0229398c
        .extern func_ov004_021e2e1c
        .extern func_ov004_021e3620
        .extern func_ov004_021e37f8
        .extern func_ov004_021e38ac
        .extern func_ov004_021e3c34
        .extern func_ov004_021e7744
        .extern func_ov004_021f3ebc
        .extern func_ov004_021f3f18
        .extern func_ov004_021f7bc8
        .extern func_ov004_021f7ce8
        .extern func_ov004_021f8988
        .global func_ov004_021f3fdc
        .arm
func_ov004_021f3fdc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r2, #0x0
    ldr r0, _LIT1
    strh r2, [r1]
    strb r2, [r0]
    bl func_ov004_021f3f18
    mov r0, #0x33
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3620
    bl func_ov004_021e3c34
    mov r0, #0x2
    bl func_ov004_021e38ac
    mov r0, #0x33
    bl func_ov004_021e37f8
    mov r0, #0x0
    bl func_ov004_021e2e1c
    bl func_ov004_021f7ce8
    bl func_ov004_021f7bc8
    mov r0, #0xa
    bl func_ov004_021f8988
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0229398c
_LIT1: .word data_ov004_02293988
_LIT2: .word func_ov004_021f3ebc
