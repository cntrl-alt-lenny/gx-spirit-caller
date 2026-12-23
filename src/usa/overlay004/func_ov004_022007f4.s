; func_ov004_022007f4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a8c
        .extern func_ov004_021fe70c
        .extern func_ov004_021ff6cc
        .extern func_ov004_02200000
        .global func_ov004_022007f4
        .arm
func_ov004_022007f4:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r4, r1
    ldrb r1, [r4, #0x11]
    mov r5, r0
    cmp r1, #0x0
    beq .L_24
    add r0, r4, #0xc
    bl func_ov004_021ff6cc
.L_24:
    mov r0, r4
    bl func_ov004_02200000
    ldr r0, _LIT0
    mov r1, r4
    ldr r0, [r0]
    ldr r0, [r0, r5, lsl #0x6]
    bl func_ov004_021fe70c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293a8c
