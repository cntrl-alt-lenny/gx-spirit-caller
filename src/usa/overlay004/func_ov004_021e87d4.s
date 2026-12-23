; func_ov004_021e87d4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022091a8
        .extern data_ov004_022091aa
        .extern data_ov004_022091ac
        .extern data_ov004_022091ae
        .extern data_ov004_02293900
        .extern func_ov004_021e39e4
        .extern func_ov004_021f8988
        .global func_ov004_021e87d4
        .arm
func_ov004_021e87d4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    cmp r0, #0x1
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    cmp r0, #0x3
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    ldr r1, _LIT0
    mov r0, #0x8
    ldrb r2, [r1]
    eor r2, r2, #0x1
    strb r2, [r1]
    bl func_ov004_021f8988
    ldr r0, _LIT0
    ldr ip, _LIT1
    ldrb r0, [r0]
    ldr r1, _LIT2
    ldr r2, _LIT3
    mov lr, r0, lsl #0x3
    ldr r3, _LIT4
    ldrh r0, [ip, lr]
    ldrh r1, [r1, lr]
    ldrh r2, [r2, lr]
    ldrh r3, [r3, lr]
    bl func_ov004_021e39e4
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293900
_LIT1: .word data_ov004_022091a8
_LIT2: .word data_ov004_022091ac
_LIT3: .word data_ov004_022091aa
_LIT4: .word data_ov004_022091ae
