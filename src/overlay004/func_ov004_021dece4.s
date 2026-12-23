; func_ov004_021dece4 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02292548
        .extern data_ov004_02292558
        .extern func_0207b888
        .extern func_0207be90
        .extern func_0207bfd4
        .extern func_ov004_021ded68
        .global func_ov004_021dece4
        .thumb
func_ov004_021dece4:
    push {lr}
    sub sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x8
    bhi .L_68
    add r0, r0, r0
    add r0, pc
    ldrh r0, [r0, #0x8]
    lsl r0, r0, #0x10
    asr r0, r0, #0x10
    add r0, pc
    bx r0
.L_1a:
    .short .L_68 - .L_1a + 1
    .short .L_52 - .L_1a + 1
    .short .L_68 - .L_1a + 1
    .short .L_68 - .L_1a + 1
    .short .L_68 - .L_1a + 1
    .short .L_2c - .L_1a + 1
    .short .L_68 - .L_1a + 1
    .short .L_42 - .L_1a + 1
    .short .L_68 - .L_1a + 1
.L_2c:
    mov r0, #0x0
    add r1, r0, #0x0
    add r2, r0, #0x0
    bl func_0207be90
    cmp r0, #0x3
    beq .L_70
    mov r0, #0x0
    add sp, #0x4
    pop {r3}
    bx r3
.L_42:
    bl func_0207b888
    cmp r0, #0x3
    beq .L_70
    mov r0, #0x0
    add sp, #0x4
    pop {r3}
    bx r3
.L_52:
    ldr r0, _LIT1
    ldr r0, [r0]
    ldr r1, _LIT2
    bl func_0207bfd4
    cmp r0, #0x3
    beq .L_70
    mov r0, #0x0
    add sp, #0x4
    pop {r3}
    bx r3
.L_68:
    mov r0, #0x0
    add sp, #0x4
    pop {r3}
    bx r3
.L_70:
    mov r0, #0x1
    add sp, #0x4
    pop {r3}
    bx r3
_LIT0: .word data_ov004_02292558
_LIT1: .word data_ov004_02292548
_LIT2: .word func_ov004_021ded68
