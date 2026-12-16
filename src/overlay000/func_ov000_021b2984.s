; func_ov000_021b2984 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_02037208
        .extern func_ov000_021b18c8
        .extern func_ov000_021b1910
        .global func_ov000_021b2984
        .arm
func_ov000_021b2984:
    stmdb sp!, {r3, lr}
    ldr r0, [r0]
    cmp r0, #0xb0
    bgt .L_20
    bge .L_5c
    cmp r0, #0xa0
    beq .L_5c
    b .L_64
.L_20:
    sub r1, r0, #0xc1
    cmp r1, #0x4
    addls pc, pc, r1, lsl #0x2
    b .L_64
    b .L_44
    b .L_44
    b .L_64
    b .L_50
    b .L_50
.L_44:
    mov r0, #0x1
    bl func_ov000_021b1910
    b .L_74
.L_50:
    mov r0, #0x2
    bl func_ov000_021b1910
    b .L_74
.L_5c:
    bl func_ov000_021b18c8
    b .L_74
.L_64:
    mvn r1, #0x0
    mov r2, #0x0
    mov r3, #0x1
    bl func_02037208
.L_74:
    mov r0, #0x1
    ldmia sp!, {r3, pc}
