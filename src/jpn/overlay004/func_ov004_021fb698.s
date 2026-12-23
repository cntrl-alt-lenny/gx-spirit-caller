; func_ov004_021fb698 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a08
        .extern func_02093b08
        .extern func_0209eef4
        .extern func_ov004_021fc088
        .extern func_ov004_021fc9d0
        .global func_ov004_021fb698
        .arm
func_ov004_021fb698:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x40]
    cmp r0, #0x1
    beq .L_20
    bl func_02093b08
.L_20:
    mov r0, #0x3
    bl func_ov004_021fc9d0
    ldr r0, _LIT1
    bl func_0209eef4
    cmp r0, #0x2
    addeq sp, sp, #0x4
    moveq r0, #0x1
    ldmeqia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021fc9d0
    mov r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a08
_LIT1: .word func_ov004_021fc088
