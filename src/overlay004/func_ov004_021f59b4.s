; func_ov004_021f59b4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c08
        .extern func_0203cbc0
        .extern func_0203cc58
        .extern func_ov004_021e4030
        .extern func_ov004_021e7958
        .extern func_ov004_021efa58
        .extern func_ov004_021f5af8
        .extern func_ov004_021f8b84
        .extern func_ov004_021f8be8
        .extern func_ov004_02200aac
        .global func_ov004_021f59b4
        .arm
func_ov004_021f59b4:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r5, r0
    bl func_0203cc58
    movs r4, r0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    bl func_ov004_021e4030
    bl func_ov004_021f8b84
    cmp r4, #0x0
    ble .L_44
    ldr r1, _LIT0
    mov r2, #0x1
    mov r0, #0x11
    strb r2, [r1]
    bl func_ov004_021f8be8
    b .L_54
.L_44:
    bl func_0203cbc0
    bl func_ov004_021efa58
    mov r0, #0x12
    bl func_ov004_021f8be8
.L_54:
    ldr r0, _LIT1
    bl func_ov004_021e7958
    mov r1, r5
    mov r0, #0x0
    bl func_ov004_02200aac
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293c08
_LIT1: .word func_ov004_021f5af8
