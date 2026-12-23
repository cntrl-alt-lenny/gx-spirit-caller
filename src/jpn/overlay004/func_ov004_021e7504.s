; func_ov004_021e7504 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938c4
        .extern data_ov004_022938c8
        .extern func_ov004_021de424
        .extern func_ov004_021f8048
        .extern func_ov004_021ff6cc
        .global func_ov004_021e7504
        .arm
func_ov004_021e7504:
    stmdb sp!, {r4, lr}
    mov r4, r0
    bl func_ov004_021de424
    cmp r4, #0x0
    beq .L_44
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrb r0, [r1, #0x116]
    cmp r0, #0x0
    bne .L_44
    ldr r0, _LIT1
    ldrb r0, [r0]
    cmp r0, #0x1
    bne .L_44
    ldr r0, _LIT2
    add r0, r1, r0
    bl func_ov004_021f8048
.L_44:
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022938c8
_LIT1: .word data_ov004_022938c4
_LIT2: .word 0x00000117
