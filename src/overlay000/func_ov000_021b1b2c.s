; func_ov000_021b1b2c - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c9c18
        .extern func_ov000_021ace14
        .global func_ov000_021b1b2c
        .arm
func_ov000_021b1b2c:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    ldr r5, _LIT0
    mov r8, r0
    mov r7, r1
    mov r6, #0x0
    mov r4, #0x1
.L_18:
    tst r8, r4, lsl r6
    beq .L_2c
    mov r0, r5
    mov r1, r7
    bl func_ov000_021ace14
.L_2c:
    add r6, r6, #0x1
    cmp r6, #0x2
    add r5, r5, #0xa0
    blt .L_18
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov000_021c9c18
