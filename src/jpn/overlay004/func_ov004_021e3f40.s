; func_ov004_021e3f40 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938bc
        .extern func_ov004_021fe224
        .extern func_ov004_021ff0b4
        .extern func_ov004_021ff6cc
        .extern func_ov004_022000b0
        .extern func_ov004_0220084c
        .global func_ov004_021e3f40
        .arm
func_ov004_021e3f40:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    mov r1, r0
    mov r0, #0x0
    bl func_ov004_0220084c
    mov r7, #0x0
    ldr r8, _LIT0
    mov r5, r7
.L_1c:
    mov r6, r5
    mov r4, r7, lsl #0x4
.L_24:
    ldr r0, [r8]
    add r0, r4, r0
    ldr r0, [r0, r6, lsl #0x2]
    bl func_ov004_021ff0b4
    cmp r7, #0x0
    bne .L_4c
    ldr r0, [r8]
    add r0, r0, r6, lsl #0x2
    ldr r0, [r0, #0x104]
    bl func_ov004_021fe224
.L_4c:
    add r6, r6, #0x1
    cmp r6, #0x4
    blt .L_24
    add r7, r7, #0x1
    cmp r7, #0x3
    blt .L_1c
    ldr r4, _LIT0
    mov r5, #0x0
.L_6c:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0xfc]
    bl func_ov004_021fe224
    add r5, r5, #0x1
    cmp r5, #0x2
    blt .L_6c
    ldr r4, _LIT0
    mov r5, #0x0
.L_90:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0xec]
    bl func_ov004_022000b0
    add r5, r5, #0x1
    cmp r5, #0x4
    blt .L_90
    ldr r4, _LIT0
    mov r5, #0x0
.L_b4:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x30]
    bl func_ov004_022000b0
    add r5, r5, #0x1
    cmp r5, #0x2f
    blt .L_b4
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_022938bc
