; func_ov000_021b4db4 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_ov011_021d2290
        .global func_ov000_021b4db4
        .arm
func_ov000_021b4db4:
    stmdb sp!, {r0, r1, r2, r3}
    stmdb sp!, {r3, r4, lr}
    sub sp, sp, #0xc
    add r0, sp, #0x4
    add r2, sp, #0x20
    mov r4, r1
    ldmia r2, {r1, r2}
    bl func_ov011_021d2290
    ldrh r3, [sp, #0x4]
    ldrh r2, [sp, #0x6]
    ldrsh r1, [r4]
    strh r3, [sp]
    ldrsh r0, [sp]
    strh r2, [sp, #0x2]
    strh r3, [sp, #0x8]
    cmp r1, r0
    ldreqsh r1, [r4, #0x2]
    ldreqsh r0, [sp, #0x2]
    strh r2, [sp, #0xa]
    cmpeq r1, r0
    moveq r0, #0x1
    movne r0, #0x0
    add sp, sp, #0xc
    ldmia sp!, {r3, r4, lr}
    add sp, sp, #0x10
    bx lr
