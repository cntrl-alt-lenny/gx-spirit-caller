; func_ov000_021b2a00 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_02036590
        .extern func_02037208
        .extern func_ov000_021b1888
        .extern func_ov000_021b1910
        .global func_ov000_021b2a00
        .arm
func_ov000_021b2a00:
    stmdb sp!, {r3, lr}
    ldr r0, [r0]
    mvn r1, #0x0
    cmp r0, r1
    beq .L_78
    cmp r0, #0xb0
    bgt .L_2c
    bge .L_5c
    cmp r0, #0xa0
    beq .L_5c
    b .L_64
.L_2c:
    sub r1, r0, #0xc1
    cmp r1, #0x4
    addls pc, pc, r1, lsl #0x2
    b .L_64
    b .L_50
    b .L_50
    b .L_64
    b .L_50
    b .L_50
.L_50:
    mov r0, #0x0
    bl func_ov000_021b1910
    b .L_90
.L_5c:
    bl func_ov000_021b1888
    b .L_90
.L_64:
    mvn r1, #0x0
    mov r2, #0x0
    mov r3, #0x1
    bl func_02037208
    b .L_90
.L_78:
    rsb r0, r1, #0x8f00000
    mov r1, #0x0
    bl func_02036590
    mov r0, #0x0
    bl func_ov000_021b1910
    bl func_ov000_021b1888
.L_90:
    mov r0, #0x1
    ldmia sp!, {r3, pc}
