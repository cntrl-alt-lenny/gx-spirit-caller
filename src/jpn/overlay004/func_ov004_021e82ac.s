; func_ov004_021e82ac - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938f8
        .extern func_02093b08
        .extern func_ov004_021def1c
        .global func_ov004_021e82ac
        .arm
func_ov004_021e82ac:
    stmdb sp!, {lr}
    sub sp, sp, #0xec
    ldr r1, _LIT0
    ldr r1, [r1]
    ldr r1, [r1]
    cmp r1, #0x7
    addls pc, pc, r1, lsl #0x2
    b .L_b0
    b .L_40
    b .L_40
    b .L_4c
    b .L_40
    b .L_58
    b .L_40
    b .L_64
    b .L_ac
.L_40:
    add sp, sp, #0xec
    mov r0, #0x0
    ldmia sp!, {pc}
.L_4c:
    add sp, sp, #0xec
    mov r0, #0x1
    ldmia sp!, {pc}
.L_58:
    add sp, sp, #0xec
    mov r0, #0x2
    ldmia sp!, {pc}
.L_64:
    add r0, sp, #0x0
    bl func_ov004_021def1c
    cmp r0, #0x1
    beq .L_78
    bl func_02093b08
.L_78:
    ldr r0, [sp, #0x20]
    cmp r0, #0x0
    blt .L_a0
    cmp r0, #0x3
    bgt .L_a0
    ldr r0, [sp, #0x24]
    cmp r0, #0x1
    addeq sp, sp, #0xec
    moveq r0, #0x3
    ldmeqia sp!, {pc}
.L_a0:
    add sp, sp, #0xec
    mov r0, #0x5
    ldmia sp!, {pc}
.L_ac:
    mov r0, #0x4
.L_b0:
    add sp, sp, #0xec
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022938f8
