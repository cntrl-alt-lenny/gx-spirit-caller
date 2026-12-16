; func_ov000_021b244c - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_ov000_021ace4c
        .extern func_ov000_021ace6c
        .extern func_ov000_021acef8
        .extern func_ov000_021ad3e8
        .extern func_ov000_021ad484
        .extern func_ov000_021af3f0
        .extern func_ov000_021af420
        .global func_ov000_021b244c
        .arm
func_ov000_021b244c:
    stmdb sp!, {r3, lr}
    ldr r0, [r0]
    cmp r0, #0x0
    bne .L_44
    bl func_ov000_021ace6c
    cmp r0, #0x0
    beq .L_2c
    mov r0, #0x0
    bl func_ov000_021ace4c
    mov r0, #0x0
    bl func_ov000_021acef8
.L_2c:
    bl func_ov000_021ad484
    cmp r0, #0x0
    bne .L_54
    bl func_ov000_021ad3e8
    bl func_ov000_021af3f0
    b .L_54
.L_44:
    bl func_ov000_021ad484
    cmp r0, #0x0
    beq .L_54
    bl func_ov000_021af420
.L_54:
    mov r0, #0x1
    ldmia sp!, {r3, pc}
