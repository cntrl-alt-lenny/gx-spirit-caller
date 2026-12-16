; func_ov000_021b5500 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern Fill32
        .extern Task_InvokeLocked
        .extern Task_PostLocked
        .global func_ov000_021b5500
        .arm
func_ov000_021b5500:
    stmdb sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, lr}
    mov sl, r0
    mov r1, sl
    mov r0, #0x0
    mov r2, #0x44
    bl Fill32
    mov r0, #0x1800
    mov r1, #0x4
    mov r2, #0x0
    bl Task_PostLocked
    str r0, [sl, #0x38]
    mov r1, r0
    mov r0, #0x0
    mov r2, #0x1800
    bl Fill32
    mov r8, #0x0
    mov r9, r8
    mov r6, r8
    mov fp, r8
    mov r5, #0x8
    mov r4, r8
.L_54:
    ldr r1, [sl, #0x38]
    ldr r0, [r1, r9]
    add r7, r1, r9
    cmp r0, #0x0
    beq .L_70
    bl Task_InvokeLocked
    str r6, [r7]
.L_70:
    mov r0, #0x10
    mov r1, #0x4
    mov r2, #0x0
    bl Task_PostLocked
    stmia r7, {r0, r4, r5}
    ldr r1, [r7]
    cmp r1, #0x0
    beq .L_a4
    ldr r2, [r7, #0x8]
    mov r0, r4
    mov r2, r2, lsl #0x1
    bl Fill32
    str fp, [r7, #0x4]
.L_a4:
    add r8, r8, #0x1
    cmp r8, #0x200
    add r9, r9, #0xc
    blt .L_54
    ldr r0, [sl, #0x3c]
    mov r1, #0x10000
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    orr r2, r0, #0x200000
    rsb r1, r1, #0x0
    and r0, r2, r1
    orr r0, r0, #0x200
    str r0, [sl, #0x3c]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, pc}
