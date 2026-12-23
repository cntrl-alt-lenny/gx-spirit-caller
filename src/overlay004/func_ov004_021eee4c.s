; func_ov004_021eee4c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bbc
        .extern func_ov004_021ef054
        .global func_ov004_021eee4c
        .arm
func_ov004_021eee4c:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0x4
    mov r6, #0x0
    mov r4, r6
    ldr r0, _LIT0
    mov ip, r6
    mov r1, #0x20
    mov r2, #0x30
.L_20:
    ldr r3, [r0]
    mov r5, ip
    add r3, r3, #0x8
    add r7, r3, r4
.L_30:
    ldrb r3, [r7, r5]
    add lr, r7, r5
    cmp r3, #0x30
    beq .L_50
    cmp r3, #0x20
    beq .L_50
    cmp r3, #0x0
    bne .L_6c
.L_50:
    cmp r5, #0x2
    moveq r3, r2
    movne r3, r1
    add r5, r5, #0x1
    strb r3, [lr]
    cmp r5, #0x3
    blt .L_30
.L_6c:
    add r6, r6, #0x1
    cmp r6, #0x4
    add r4, r4, #0x3
    blt .L_20
    bl func_ov004_021ef054
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_02293bbc
