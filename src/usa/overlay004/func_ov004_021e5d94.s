; func_ov004_021e5d94 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022938c0
        .extern func_ov004_021fe224
        .extern func_ov004_021ff0b4
        .extern func_ov004_021ff6cc
        .extern func_ov004_022000b0
        .extern func_ov004_0220084c
        .global func_ov004_021e5d94
        .arm
func_ov004_021e5d94:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r1, r0
    mov r0, #0x0
    bl func_ov004_0220084c
    mov r5, #0x0
    ldr r4, _LIT0
.L_1c:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x48]
    bl func_ov004_021fe224
    ldr r0, [r4]
    ldr r0, [r0, r5, lsl #0x2]
    bl func_ov004_021ff0b4
    add r5, r5, #0x1
    cmp r5, #0x4
    blt .L_1c
    ldr r4, _LIT0
    mov r5, #0x0
.L_4c:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x40]
    bl func_ov004_021fe224
    add r5, r5, #0x1
    cmp r5, #0x2
    blt .L_4c
    ldr r4, _LIT0
    mov r5, #0x0
.L_70:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x38]
    bl func_ov004_022000b0
    add r5, r5, #0x1
    cmp r5, #0x2
    blt .L_70
    ldr r4, _LIT0
    mov r5, #0x0
.L_94:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x10]
    bl func_ov004_022000b0
    add r5, r5, #0x1
    cmp r5, #0xa
    blt .L_94
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_022938c0
