; func_ov004_021fc9d0 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0220b020
        .extern data_ov004_0220b240
        .extern data_ov004_0220b248
        .extern data_ov004_02293a04
        .extern data_ov004_02293a08
        .global func_ov004_021fc9d0
        .arm
func_ov004_021fc9d0:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, r0
    ldr ip, [r1]
    cmp ip, #0x0
    beq .L_38
    ldr r0, _LIT1
    ldr r2, _LIT2
    ldr r0, [r0]
    ldr r1, _LIT3
    ldr r3, [r0, #0x40]
    mov r0, #0x8000000
    ldr r2, [r2, r3, lsl #0x2]
    blx ip
.L_38:
    ldr r1, _LIT1
    ldr r0, _LIT0
    ldr r2, [r1]
    str r4, [r2, #0x40]
    ldr r3, [r0]
    cmp r3, #0x0
    ldmeqia sp!, {r4, pc}
    ldr r1, [r1]
    ldr r0, _LIT2
    ldr r2, [r1, #0x40]
    ldr r1, _LIT4
    ldr r2, [r0, r2, lsl #0x2]
    mov r0, #0x8000000
    blx r3
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293a04
_LIT1: .word data_ov004_02293a08
_LIT2: .word data_ov004_0220b020
_LIT3: .word data_ov004_0220b240
_LIT4: .word data_ov004_0220b248
