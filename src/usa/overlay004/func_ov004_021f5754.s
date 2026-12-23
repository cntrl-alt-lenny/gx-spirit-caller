; func_ov004_021f5754 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939a8
        .extern func_0203cb70
        .extern func_0203cc08
        .extern func_ov004_021e3e1c
        .extern func_ov004_021e7744
        .extern func_ov004_021ef7f8
        .extern func_ov004_021f5898
        .extern func_ov004_021f8924
        .extern func_ov004_021f8988
        .extern func_ov004_0220084c
        .global func_ov004_021f5754
        .arm
func_ov004_021f5754:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r5, r0
    bl func_0203cc08
    movs r4, r0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    bl func_ov004_021e3e1c
    bl func_ov004_021f8924
    cmp r4, #0x0
    ble .L_44
    ldr r1, _LIT0
    mov r2, #0x1
    mov r0, #0x11
    strb r2, [r1]
    bl func_ov004_021f8988
    b .L_54
.L_44:
    bl func_0203cb70
    bl func_ov004_021ef7f8
    mov r0, #0x12
    bl func_ov004_021f8988
.L_54:
    ldr r0, _LIT1
    bl func_ov004_021e7744
    mov r1, r5
    mov r0, #0x0
    bl func_ov004_0220084c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_022939a8
_LIT1: .word func_ov004_021f5898
