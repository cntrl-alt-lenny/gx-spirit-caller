; func_ov004_021e8d3c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022091a8
        .extern data_ov004_022091aa
        .extern data_ov004_022091ac
        .extern data_ov004_022091ae
        .extern data_ov004_02293900
        .extern func_ov004_021e3620
        .extern func_ov004_021e39e4
        .extern func_ov004_021e3c54
        .extern func_ov004_021e7744
        .extern func_ov004_021e8bec
        .extern func_ov004_021e8c48
        .extern func_ov004_021f8ac0
        .global func_ov004_021e8d3c
        .arm
func_ov004_021e8d3c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e8c48
    mov r0, #0x0
    bl func_ov004_021e3c54
    mov r0, #0x2e
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3620
    mov r0, #0x4
    bl func_ov004_021f8ac0
    ldr r0, _LIT0
    ldr r3, _LIT1
    ldrb r0, [r0]
    ldr r1, _LIT2
    ldr r2, _LIT3
    mov ip, r0, lsl #0x3
    ldrh r0, [r3, ip]
    ldrh r1, [r1, ip]
    ldrh r2, [r2, ip]
    ldr r3, _LIT4
    ldrh r3, [r3, ip]
    bl func_ov004_021e39e4
    ldr r0, _LIT5
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293900
_LIT1: .word data_ov004_022091a8
_LIT2: .word data_ov004_022091ac
_LIT3: .word data_ov004_022091aa
_LIT4: .word data_ov004_022091ae
_LIT5: .word func_ov004_021e8bec
