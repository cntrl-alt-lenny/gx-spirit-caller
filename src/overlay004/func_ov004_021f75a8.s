; func_ov004_021f75a8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c28
        .extern func_0208bde0
        .extern func_ov004_021f8ba4
        .extern func_ov004_021f8bc8
        .global func_ov004_021f75a8
        .arm
func_ov004_021f75a8:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    ldr r1, [r1]
    ldrb r1, [r1, #0x1a]
    subs r4, r1, r0
    rsbmi r4, r4, #0x0
    cmp r4, #0x2
    movlt r0, #0x0
    blt .L_3c
    cmp r4, #0x6
    movge r0, #0x7f
    bge .L_3c
    rsb r1, r4, #0x6
    mov r0, #0x7f
    bl func_0208bde0
.L_3c:
    bl func_ov004_021f8bc8
    cmp r4, #0x2
    mvnlt r1, #0xff
    blt .L_68
    cmp r4, #0x6
    movge r1, #0x100
    bge .L_68
    rsb r1, r4, #0x6
    mov r0, #0x200
    bl func_0208bde0
    sub r1, r0, #0x100
.L_68:
    ldr r0, _LIT1
    bl func_ov004_021f8ba4
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293c28
_LIT1: .word 0x0000ffff
