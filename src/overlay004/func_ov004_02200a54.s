; func_ov004_02200a54 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293cec
        .extern func_ov004_021fe96c
        .extern func_ov004_021ff92c
        .extern func_ov004_02200260
        .global func_ov004_02200a54
        .arm
func_ov004_02200a54:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r4, r1
    ldrb r1, [r4, #0x11]
    mov r5, r0
    cmp r1, #0x0
    beq .L_24
    add r0, r4, #0xc
    bl func_ov004_021ff92c
.L_24:
    mov r0, r4
    bl func_ov004_02200260
    ldr r0, _LIT0
    mov r1, r4
    ldr r0, [r0]
    ldr r0, [r0, r5, lsl #0x6]
    bl func_ov004_021fe96c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293cec
