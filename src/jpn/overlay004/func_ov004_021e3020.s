; func_ov004_021e3020 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293868
        .extern func_ov004_021fe224
        .extern func_ov004_021ff6cc
        .extern func_ov004_0220084c
        .global func_ov004_021e3020
        .arm
func_ov004_021e3020:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r1, r0
    mov r0, #0x0
    bl func_ov004_0220084c
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r1, [r0, #0x10]
    cmp r1, #0x0
    beq .L_30
    mov r0, #0x0
    bl func_ov004_0220084c
.L_30:
    ldr r4, _LIT0
    mov r5, #0x0
.L_38:
    ldr r0, [r4]
    ldr r0, [r0, r5, lsl #0x2]
    cmp r0, #0x0
    beq .L_4c
    bl func_ov004_021fe224
.L_4c:
    add r5, r5, #0x1
    cmp r5, #0x2
    blt .L_38
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x8]
    bl func_ov004_021fe224
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293868
