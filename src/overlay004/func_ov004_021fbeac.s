; func_ov004_021fbeac - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c68
        .global func_ov004_021fbeac
        .arm
func_ov004_021fbeac:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r4, #0x0
    mov r2, r4
    mov r5, r4
    mov r3, #0x1
.L_18:
    mov r1, r3, lsl r5
    ands r1, r0, r1
    beq .L_3c
    add r1, r5, #0x1
    add r2, r2, #0x1
    mov r1, r1, lsl #0x10
    mov r2, r2, lsl #0x10
    mov r4, r1, asr #0x10
    mov r2, r2, lsr #0x10
.L_3c:
    add r1, r5, #0x1
    mov r1, r1, lsl #0x10
    mov r5, r1, asr #0x10
    cmp r5, #0x10
    blt .L_18
    cmp r2, #0x1
    addls sp, sp, #0x4
    movls r0, r4
    ldmlsia sp!, {r4, r5, pc}
    ldr lr, _LIT0
    ldr r3, _LIT1
    ldr r5, [lr]
    ldr ip, _LIT2
    ldr r4, [r5, #0x58]
    mov r1, #0x0
    mla r3, r4, r3, ip
    str r3, [r5, #0x58]
    ldr r3, [lr]
    ldr r3, [r3, #0x58]
    and r3, r3, #0xff
    mul r3, r2, r3
    mov r2, r3, lsl #0x8
    mov r3, r2, lsr #0x10
.L_98:
    ands r2, r0, #0x1
    beq .L_c4
    cmp r3, #0x0
    addeq r0, r1, #0x1
    moveq r0, r0, lsl #0x10
    addeq sp, sp, #0x4
    moveq r0, r0, asr #0x10
    ldmeqia sp!, {r4, r5, pc}
    sub r2, r3, #0x1
    mov r2, r2, lsl #0x10
    mov r3, r2, lsr #0x10
.L_c4:
    add r1, r1, #0x1
    mov r1, r1, lsl #0x10
    mov r0, r0, lsl #0xf
    mov r1, r1, asr #0x10
    cmp r1, #0x10
    mov r0, r0, lsr #0x10
    blt .L_98
    mov r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293c68
_LIT1: .word 0x00010dcd
_LIT2: .word 0x00003039
