; func_ov004_021ee398 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209544
        .extern data_ov004_0220955c
        .extern data_ov004_02293bb8
        .global func_ov004_021ee398
        .arm
func_ov004_021ee398:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrb r0, [r1, #0x29]
    ldr lr, [r1, #0x4]
    ldr r1, _LIT1
    cmp r0, #0x20
    and r3, r0, #0xf
    mov r2, r0, asr #0x4
    movcs r3, #0xf
    ldrb ip, [r1, r3]
    ldr r0, _LIT2
    movcs r2, #0x1
    ldrb r2, [r0, r2]
    ldr r3, [lr]
    ldr r1, _LIT3
    ldr r0, _LIT4
    and r1, r3, r1
    and r2, r2, #0xff
    and r3, ip, r0
    orr r0, r1, r2
    orr r0, r0, r3, lsl #0x10
    str r0, [lr]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bb8
_LIT1: .word data_ov004_0220955c
_LIT2: .word data_ov004_02209544
_LIT3: .word 0xfe00ff00
_LIT4: .word 0x000001ff
