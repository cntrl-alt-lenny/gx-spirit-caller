; func_ov000_021b4cdc - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern Fill32
        .extern Task_InvokeLocked
        .extern Task_PostLocked
        .global func_ov000_021b4cdc
        .arm
func_ov000_021b4cdc:
    stmdb sp!, {r4, lr}
    mov r4, r0
    ldr r0, [r4, #0xc]
    cmp r0, #0x0
    beq .L_20
    bl Task_InvokeLocked
    mov r0, #0x0
    str r0, [r4, #0xc]
.L_20:
    mov r0, #0x100
    mov r1, #0x4
    mov r2, #0x0
    bl Task_PostLocked
    str r0, [r4, #0xc]
    mov r0, #0x40
    str r0, [r4, #0x14]
    mov r0, #0x0
    str r0, [r4, #0x10]
    ldr r1, [r4, #0xc]
    cmp r1, #0x0
    beq .L_64
    ldr r2, [r4, #0x14]
    mov r2, r2, lsl #0x2
    bl Fill32
    mov r0, #0x0
    str r0, [r4, #0x10]
.L_64:
    ldr r0, [r4]
    cmp r0, #0x0
    beq .L_7c
    bl Task_InvokeLocked
    mov r0, #0x0
    str r0, [r4]
.L_7c:
    mov r0, #0x1800
    mov r1, #0x4
    mov r2, #0x0
    bl Task_PostLocked
    str r0, [r4]
    mov r0, #0x200
    str r0, [r4, #0x8]
    mov r0, #0x0
    str r0, [r4, #0x4]
    ldr r1, [r4]
    cmp r1, #0x0
    beq .L_c4
    ldr r3, [r4, #0x8]
    mov r2, #0xc
    mul r2, r3, r2
    bl Fill32
    mov r0, #0x0
    str r0, [r4, #0x4]
.L_c4:
    ldr r0, [r4, #0x2c]
    bic r0, r0, #0x1
    orr r0, r0, #0x1
    str r0, [r4, #0x2c]
    ldmia sp!, {r4, pc}
