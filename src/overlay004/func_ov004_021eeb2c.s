; func_ov004_021eeb2c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209540
        .extern data_ov004_02293bb8
        .extern func_ov004_021e3834
        .extern func_ov004_021e3ac0
        .extern func_ov004_021e3e68
        .extern func_ov004_021e78e0
        .extern func_ov004_021e7958
        .extern func_ov004_021ee398
        .extern func_ov004_021ee414
        .extern func_ov004_021ee9f8
        .extern func_ov004_021eea54
        .extern func_ov004_021f882c
        .extern func_ov004_021fe7f0
        .extern func_ov004_021ff18c
        .extern func_ov004_021ff97c
        .extern func_ov004_02200740
        .global func_ov004_021eeb2c
        .arm
func_ov004_021eeb2c:
    stmdb sp!, {lr}
    sub sp, sp, #0xc
    ldr r1, _LIT0
    mov r0, #0x2c
    ldrb r3, [r1]
    ldrb r2, [r1, #0x1]
    mov r1, #0x4
    strb r3, [sp]
    strb r2, [sp, #0x1]
    bl func_ov004_021ff97c
    ldr r2, _LIT1
    add r1, sp, #0x8
    str r0, [r2]
    add r0, sp, #0x4
    bl func_ov004_021e78e0
    ldr r0, [sp, #0x4]
    cmp r0, #0x0
    bne .L_78
    ldr r0, _LIT1
    ldr r0, [r0]
    add r0, r0, #0x8
    bl func_ov004_021f882c
    ldr r0, _LIT1
    mov r1, #0x20
    ldr r0, [r0]
    add r0, r0, #0x8
    bl func_ov004_02200740
    ldr r1, _LIT1
    ldr r1, [r1]
    strb r0, [r1, #0x29]
.L_78:
    bl func_ov004_021eea54
    ldr r0, [sp, #0x4]
    add r0, r0, #0x9
    bl func_ov004_021e3e68
    ldr r0, [sp, #0x8]
    cmp r0, #0x1
    bne .L_a8
    mov r0, #0x35
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3834
    b .L_c0
.L_a8:
    ldr r2, [sp, #0x4]
    add r0, sp, #0x0
    ldrb r0, [r0, r2]
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3834
.L_c0:
    mov r0, #0x2
    bl func_ov004_021e3ac0
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021ff18c
    ldr r2, _LIT1
    mov r1, #0x3e
    ldr r2, [r2]
    str r0, [r2]
    mov r0, #0x0
    bl func_ov004_021fe7f0
    ldr r1, _LIT1
    ldr r2, [r1]
    str r0, [r2, #0x4]
    ldr r0, [r1]
    ldr r1, [r0, #0x4]
    ldrh r0, [r1, #0x4]
    bic r0, r0, #0xc00
    orr r0, r0, #0xc00
    strh r0, [r1, #0x4]
    bl func_ov004_021ee398
    bl func_ov004_021ee414
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0xc
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02209540
_LIT1: .word data_ov004_02293bb8
_LIT2: .word func_ov004_021ee9f8
