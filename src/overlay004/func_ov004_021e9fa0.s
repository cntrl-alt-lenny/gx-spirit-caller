; func_ov004_021e9fa0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209478
        .extern data_ov004_02209490
        .extern data_ov004_02209492
        .extern data_ov004_02209494
        .extern data_ov004_02209496
        .extern data_ov004_02293b6c
        .extern func_ov004_021e3690
        .extern func_ov004_021e3bf8
        .extern func_ov004_021e9c78
        .extern func_ov004_021ffc50
        .extern func_ov004_021ffd4c
        .extern func_ov004_021ffd70
        .global func_ov004_021e9fa0
        .arm
func_ov004_021e9fa0:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r4, _LIT0
    mov r5, #0x0
.L_10:
    mov r0, r4
    bl func_ov004_021ffc50
    cmp r0, #0x0
    beq .L_64
    mov r0, #0x1
    bl func_ov004_021e3690
    ldr r0, _LIT1
    ldr ip, _LIT2
    strb r5, [r0]
    ldrb r0, [r0]
    ldr r1, _LIT3
    ldr r2, _LIT4
    mov lr, r0, lsl #0x3
    ldr r3, _LIT5
    ldrh r0, [ip, lr]
    ldrh r1, [r1, lr]
    ldrh r2, [r2, lr]
    ldrh r3, [r3, lr]
    bl func_ov004_021e3bf8
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_64:
    add r5, r5, #0x1
    cmp r5, #0x3
    add r4, r4, #0x8
    bcc .L_10
    mov r0, #0x1
    bl func_ov004_021ffd70
    cmp r0, #0x0
    beq .L_94
    mov r0, #0x1
    bl func_ov004_021e3690
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_94:
    mov r0, #0x2
    bl func_ov004_021ffd70
    cmp r0, #0x0
    beq .L_b4
    mov r0, #0x0
    bl func_ov004_021e3690
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_b4:
    mov r0, #0x40
    bl func_ov004_021ffd4c
    cmp r0, #0x0
    beq .L_d4
    mov r0, #0x1
    bl func_ov004_021e9c78
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_d4:
    mov r0, #0x80
    bl func_ov004_021ffd4c
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    mov r0, #0x3
    bl func_ov004_021e9c78
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02209478
_LIT1: .word data_ov004_02293b6c
_LIT2: .word data_ov004_02209490
_LIT3: .word data_ov004_02209494
_LIT4: .word data_ov004_02209492
_LIT5: .word data_ov004_02209496
