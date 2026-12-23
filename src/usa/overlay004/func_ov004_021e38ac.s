; func_ov004_021e38ac - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e7708
        .extern func_ov004_021f8f5c
        .extern func_ov004_021f94fc
        .global func_ov004_021e38ac
        .arm
func_ov004_021e38ac:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    mov r4, r0
    add r0, sp, #0x0
    mov r1, #0x0
    bl func_ov004_021e7708
    ldr r0, [sp]
    cmp r0, #0x1
    bne .L_34
    mov r0, r4
    bl func_ov004_021f94fc
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_34:
    cmp r0, #0x2
    addne sp, sp, #0x8
    ldmneia sp!, {r4, pc}
    mov r0, r4
    bl func_ov004_021f8f5c
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
