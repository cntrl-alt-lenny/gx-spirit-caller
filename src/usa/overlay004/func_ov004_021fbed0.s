; func_ov004_021fbed0 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_0209e404
        .extern func_ov004_021fbdcc
        .extern func_ov004_021fbdf4
        .extern func_ov004_021fc9b0
        .extern func_ov004_021fc9d0
        .global func_ov004_021fbed0
        .arm
func_ov004_021fbed0:
    stmdb sp!, {r4, lr}
    mov r4, r0
    bl func_0209e404
    cmp r0, #0x8000
    bne .L_2c
    mov r0, #0x3
    bl func_ov004_021fc9b0
    mov r0, #0x9
    bl func_ov004_021fc9d0
    mov r0, #0x3
    ldmia sp!, {r4, pc}
.L_2c:
    cmp r0, #0x0
    bne .L_4c
    mov r0, #0x16
    bl func_ov004_021fc9b0
    mov r0, #0x9
    bl func_ov004_021fc9d0
    mov r0, #0x18
    ldmia sp!, {r4, pc}
.L_4c:
    sub r1, r4, #0x1
    mov r2, #0x1
    mov r1, r2, lsl r1
    ands r1, r1, r0
    bne .L_88
.L_60:
    add r1, r4, #0x1
    mov r1, r1, lsl #0x10
    mov r4, r1, lsr #0x10
    cmp r4, #0x10
    movhi r0, #0x18
    ldmhiia sp!, {r4, pc}
    sub r1, r4, #0x1
    mov r1, r2, lsl r1
    ands r1, r1, r0
    beq .L_60
.L_88:
    ldr r0, _LIT0
    mov r1, r4
    bl func_ov004_021fbdcc
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    ldmia sp!, {r4, pc}
_LIT0: .word func_ov004_021fbdf4
