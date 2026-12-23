; func_ov004_021f71d0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021f70f0
        .extern func_ov004_021ffa5c
        .global func_ov004_021f71d0
        .arm
func_ov004_021f71d0:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0xc
    mov r5, #0x2
    add r4, sp, #0x0
.L_10:
    mov r0, r5
    mov r1, r4
    bl func_ov004_021f70f0
    mov r0, r4
    bl func_ov004_021ffa5c
    cmp r0, #0x0
    addne sp, sp, #0xc
    movne r0, r5
    ldmneia sp!, {r4, r5, pc}
    add r5, r5, #0x1
    cmp r5, #0x3
    ble .L_10
    mov r0, #0x0
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, pc}
