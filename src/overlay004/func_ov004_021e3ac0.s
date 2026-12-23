; func_ov004_021e3ac0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e791c
        .extern func_ov004_021f91bc
        .extern func_ov004_021f975c
        .global func_ov004_021e3ac0
        .arm
func_ov004_021e3ac0:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    mov r4, r0
    add r0, sp, #0x0
    mov r1, #0x0
    bl func_ov004_021e791c
    ldr r0, [sp]
    cmp r0, #0x1
    bne .L_34
    mov r0, r4
    bl func_ov004_021f975c
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_34:
    cmp r0, #0x2
    addne sp, sp, #0x8
    ldmneia sp!, {r4, pc}
    mov r0, r4
    bl func_ov004_021f91bc
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
