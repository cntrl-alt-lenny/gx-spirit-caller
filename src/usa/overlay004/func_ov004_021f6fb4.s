; func_ov004_021f6fb4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939bc
        .extern func_020943b0
        .global func_ov004_021f6fb4
        .arm
func_ov004_021f6fb4:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    ldr ip, _LIT0
    mov r7, r3
    ldr r3, [ip]
    mov r8, r0
    add r0, r3, #0x4
    add r6, r0, r1, lsl #0x1
    mov r5, #0x0
    cmp r7, #0x0
    ldmleia sp!, {r4, r5, r6, r7, r8, pc}
    mov r4, r2, lsl #0x1
.L_2c:
    mov r0, r8
    mov r1, r6
    mov r2, r4
    bl func_020943b0
    add r5, r5, #0x1
    cmp r5, r7
    add r8, r8, #0x40
    add r6, r6, #0x40
    blt .L_2c
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_022939bc
