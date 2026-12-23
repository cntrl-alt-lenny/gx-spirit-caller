; func_ov004_021e5fa8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b20
        .extern func_ov004_021fe484
        .extern func_ov004_021ff314
        .extern func_ov004_021ff92c
        .extern func_ov004_02200310
        .extern func_ov004_02200aac
        .global func_ov004_021e5fa8
        .arm
func_ov004_021e5fa8:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r1, r0
    mov r0, #0x0
    bl func_ov004_02200aac
    mov r5, #0x0
    ldr r4, _LIT0
.L_1c:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x48]
    bl func_ov004_021fe484
    ldr r0, [r4]
    ldr r0, [r0, r5, lsl #0x2]
    bl func_ov004_021ff314
    add r5, r5, #0x1
    cmp r5, #0x4
    blt .L_1c
    ldr r4, _LIT0
    mov r5, #0x0
.L_4c:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x40]
    bl func_ov004_021fe484
    add r5, r5, #0x1
    cmp r5, #0x2
    blt .L_4c
    ldr r4, _LIT0
    mov r5, #0x0
.L_70:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x38]
    bl func_ov004_02200310
    add r5, r5, #0x1
    cmp r5, #0x2
    blt .L_70
    ldr r4, _LIT0
    mov r5, #0x0
.L_94:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x10]
    bl func_ov004_02200310
    add r5, r5, #0x1
    cmp r5, #0xa
    blt .L_94
    ldr r0, _LIT0
    bl func_ov004_021ff92c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293b20
