; func_ov000_021b28d4 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_021040ac
        .extern data_ov000_021c7c8c
        .extern func_020373cc
        .extern func_ov000_021b284c
        .global func_ov000_021b28d4
        .arm
func_ov000_021b28d4:
    stmdb sp!, {r3, lr}
    ldr r0, [r0]
    mvn r3, #0x0
    cmp r0, r3
    ldr r1, _LIT0
    bne .L_6c
    add r0, r1, #0x1000
    ldr r0, [r0, #0xf84]
    mov r0, r0, lsl #0x1c
    movs r0, r0, lsr #0x1c
    beq .L_64
    cmp r0, #0x1
    beq .L_40
    cmp r0, #0x2
    beq .L_64
    b .L_88
.L_40:
    ldr ip, _LIT1
    mov r0, #0x23
    ldr r2, [ip, #0xb7c]
    mov r1, #0x1
    str r2, [ip, #0xb80]
    mov r2, #0x0
    str r0, [ip, #0xb7c]
    bl func_020373cc
    b .L_88
.L_64:
    bl func_ov000_021b284c
    b .L_88
.L_6c:
    ldr ip, _LIT1
    mov r1, #0x1
    ldr lr, [ip, #0xb7c]
    mov r2, #0x0
    str lr, [ip, #0xb80]
    str r0, [ip, #0xb7c]
    bl func_020373cc
.L_88:
    mov r0, #0x1
    ldmia sp!, {r3, pc}
_LIT0: .word data_ov000_021c7c8c
_LIT1: .word data_021040ac
