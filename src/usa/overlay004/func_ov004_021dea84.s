; func_ov004_021dea84 - byte-exact Thumb disassembly of USA overlay 4.

        .text
        .extern Copy32
        .extern func_0207c670
        .extern func_0207c6e8
        .extern func_0207c784
        .global func_ov004_021dea84
        .thumb
func_ov004_021dea84:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x4
    add r5, r0, #0x0
    add r7, r1, #0x0
    mov r0, #0x1
    bl func_0207c6e8
    bl func_0207c784
    add r6, r0, #0x0
    cmp r6, #0x0
    ble .L_3a
    mov r4, #0x0
    cmp r6, #0x0
    ble .L_3a
.L_1e:
    cmp r4, r7
    bge .L_3a
    lsl r0, r4, #0x10
    lsr r0, r0, #0x10
    bl func_0207c670
    add r1, r5, #0x0
    mov r2, #0xc0
    bl Copy32
    add r4, r4, #0x1
    add r5, #0xc0
    cmp r4, r6
    blt .L_1e
.L_3a:
    mov r0, #0x0
    bl func_0207c6e8
    add r0, r6, #0x0
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
