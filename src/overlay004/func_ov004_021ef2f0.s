; func_ov004_021ef2f0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bbc
        .extern func_02094688
        .extern func_020ace00
        .global func_ov004_021ef2f0
        .arm
func_ov004_021ef2f0:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldr r2, _LIT0
    mov r1, #0x3
    ldr r2, [r2]
    mov r4, r0
    ldrb r0, [r2, #0x14]
    add r3, r2, #0x8
    mul r2, r0, r1
    ldrb r1, [r3, r2]
    add r0, r3, r2
    cmp r1, #0x0
    beq .L_44
    cmp r1, #0x20
    addne sp, sp, #0x8
    movne r0, #0x1
    ldmneia sp!, {r4, pc}
.L_44:
    add r1, sp, #0x0
    mov r2, #0x3
    bl func_02094688
    mov r3, #0x0
    add r2, sp, #0x0
    strb r3, [sp, #0x3]
    mov r0, #0x20
.L_60:
    ldrb r1, [r2]
    cmp r1, #0x0
    bne .L_7c
    add r3, r3, #0x1
    cmp r3, #0x3
    strb r0, [r2], #0x1
    blt .L_60
.L_7c:
    add r0, sp, #0x0
    bl func_020ace00
    cmp r0, r4
    movge r0, #0x1
    movlt r0, #0x0
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293bbc
