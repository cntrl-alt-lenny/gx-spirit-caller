; func_ov004_021de638 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern OS_DisableIrq
        .extern OS_RestoreIrq
        .extern data_ov004_022923d0
        .extern data_ov004_022923d8
        .extern data_ov004_022923dc
        .extern data_ov004_022923f0
        .extern func_020924c0
        .extern func_ov004_021dea98
        .global func_ov004_021de638
        .thumb
func_ov004_021de638:
    push {r4, r5, lr}
    sub sp, #0x4
    mov r4, #0x1
    mov r0, #0x0
    mvn r5, r0
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x0
    bne .L_1c
    add r0, r5, #0x0
    add sp, #0x4
    pop {r4, r5}
    pop {r3}
    bx r3
.L_1c:
    bl func_ov004_021dea98
    cmp r0, #0x0
    bne .L_30
    mov r0, #0x0
    mvn r0, r0
    add sp, #0x4
    pop {r4, r5}
    pop {r3}
    bx r3
.L_30:
    ldr r0, _LIT1
    add r1, sp, #0x0
    mov r2, #0x1
    bl func_020924c0
    ldr r0, [sp]
    cmp r0, #0x14
    bhi .L_88
    add r0, r0, r0
    add r0, pc
    ldrh r0, [r0, #0x8]
    lsl r0, r0, #0x10
    asr r0, r0, #0x10
    add r0, pc
    bx r0
.L_4e:
    .short .L_88 - .L_4e + 1
    .short .L_88 - .L_4e + 1
    .short .L_88 - .L_4e + 1
    .short .L_88 - .L_4e + 1
    .short .L_8a - .L_4e + 1
    .short .L_8a - .L_4e + 1
    .short .L_88 - .L_4e + 1
    .short .L_88 - .L_4e + 1
    .short .L_88 - .L_4e + 1
    .short .L_88 - .L_4e + 1
    .short .L_88 - .L_4e + 1
    .short .L_88 - .L_4e + 1
    .short .L_88 - .L_4e + 1
    .short .L_88 - .L_4e + 1
    .short .L_88 - .L_4e + 1
    .short .L_88 - .L_4e + 1
    .short .L_88 - .L_4e + 1
    .short .L_88 - .L_4e + 1
    .short .L_88 - .L_4e + 1
    .short .L_88 - .L_4e + 1
    .short .L_78 - .L_4e + 1
.L_78:
    mov r4, #0x0
    add r5, r4, #0x0
    ldr r0, _LIT2
    ldr r0, [r0]
    ldr r1, _LIT0
    ldr r1, [r1]
    blx r1
    b .L_8a
.L_88:
    mov r4, #0x0
.L_8a:
    cmp r4, #0x0
    bne .L_30
    bl OS_DisableIrq
    mov r2, #0x0
    ldr r1, _LIT3
    str r2, [r1]
    ldr r1, _LIT0
    str r2, [r1]
    bl OS_RestoreIrq
    add r0, r5, #0x0
    add sp, #0x4
    pop {r4, r5}
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word data_ov004_022923dc
_LIT1: .word data_ov004_022923f0
_LIT2: .word data_ov004_022923d8
_LIT3: .word data_ov004_022923d0
