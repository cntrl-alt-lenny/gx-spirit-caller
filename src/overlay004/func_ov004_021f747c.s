; func_ov004_021f747c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021f7350
        .extern func_ov004_021ffbe4
        .extern func_ov004_021ffc50
        .global func_ov004_021f747c
        .arm
func_ov004_021f747c:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0xc
    add r1, sp, #0x0
    mov r0, #0x1
    bl func_ov004_021f7350
    add r0, sp, #0x0
    bl func_ov004_021ffbe4
    cmp r0, #0x0
    addne sp, sp, #0xc
    movne r0, #0x1
    ldmneia sp!, {r4, r5, pc}
    mov r5, #0x2
    add r4, sp, #0x0
.L_34:
    mov r0, r5
    mov r1, r4
    bl func_ov004_021f7350
    mov r0, r4
    bl func_ov004_021ffbe4
    cmp r0, #0x0
    addne sp, sp, #0xc
    movne r0, r5
    ldmneia sp!, {r4, r5, pc}
    add r5, r5, #0x1
    cmp r5, #0x3
    ble .L_34
    add r1, sp, #0x0
    mov r0, #0x4
    bl func_ov004_021f7350
    add r0, sp, #0x0
    bl func_ov004_021ffc50
    cmp r0, #0x0
    movne r0, #0x4
    moveq r0, #0x0
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, pc}
