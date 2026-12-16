; func_ov000_021b3774 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_ov000_021b397c
        .extern func_ov000_021b4014
        .extern func_ov000_021b4328
        .global func_ov000_021b3774
        .arm
func_ov000_021b3774:
    stmdb sp!, {r4, lr}
    mov r4, r0
    cmp r1, #0x0
    beq .L_24
    cmp r1, #0x1
    beq .L_2c
    cmp r1, #0x2
    beq .L_4c
    ldmia sp!, {r4, pc}
.L_24:
    bl func_ov000_021b397c
    ldmia sp!, {r4, pc}
.L_2c:
    bl func_ov000_021b397c
    mov r0, r4
    bl func_ov000_021b4014
    mov r0, r4
    bl func_ov000_021b4014
    mov r0, r4
    bl func_ov000_021b4014
    ldmia sp!, {r4, pc}
.L_4c:
    bl func_ov000_021b397c
    mov r0, r4
    bl func_ov000_021b4014
    mov r0, r4
    bl func_ov000_021b4328
    mov r0, r4
    bl func_ov000_021b4014
    mov r0, r4
    bl func_ov000_021b4328
    mov r0, r4
    bl func_ov000_021b4014
    mov r0, r4
    bl func_ov000_021b4328
    ldmia sp!, {r4, pc}
