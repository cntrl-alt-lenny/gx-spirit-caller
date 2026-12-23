; func_ov004_021dfb58 - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220a10c
        .extern func_ov004_021df268
        .extern func_ov004_021df2cc
        .extern func_ov004_021dfbb4
        .global func_ov004_021dfb58
        .thumb
func_ov004_021dfb58:
    push {r4, r5, lr}
    sub sp, #0xc
    add r5, r0, #0x0
    add r4, r1, #0x0
    add r0, sp, #0x0
    add r1, #0x10
    mov r2, #0x8
    bl func_ov004_021df2cc
    ldr r0, [r4, #0x10]
    lsr r1, r0, #0x3
    mov r0, #0x3f
    and r1, r0
    cmp r1, #0x38
    bcs .L_24
    mov r0, #0x38
    sub r2, r0, r1
    b .L_28
.L_24:
    mov r0, #0x78
    sub r2, r0, r1
.L_28:
    add r0, r4, #0x0
    ldr r1, _LIT0
    bl func_ov004_021dfbb4
    add r0, r4, #0x0
    add r1, sp, #0x0
    mov r2, #0x8
    bl func_ov004_021dfbb4
    add r0, r5, #0x0
    add r1, r4, #0x0
    mov r2, #0x10
    bl func_ov004_021df2cc
    add r0, r4, #0x0
    mov r1, #0x0
    mov r2, #0x58
    bl func_ov004_021df268
    add sp, #0xc
    pop {r4, r5}
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word data_ov004_0220a10c
