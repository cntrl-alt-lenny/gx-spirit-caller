; func_ov004_021e76a8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b24
        .extern data_ov004_02293b28
        .extern func_ov004_021de134
        .global func_ov004_021e76a8
        .arm
func_ov004_021e76a8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    bl func_ov004_021de134
    cmp r0, #0x0
    ldreq r1, _LIT1
    moveq r0, #0x1
    streqb r0, [r1]
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x116]
    cmp r0, #0x1
    beq .L_50
    add r0, r0, #0xfd
    and r0, r0, #0xff
    cmp r0, #0x2
    bhi .L_5c
.L_50:
    add sp, sp, #0x4
    mov r0, #0x0
    ldmia sp!, {pc}
.L_5c:
    mov r0, #0x2
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b28
_LIT1: .word data_ov004_02293b24
