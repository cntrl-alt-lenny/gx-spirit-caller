; func_ov004_021e3f60 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02208ff8
        .extern data_ov004_02208ffc
        .extern data_ov004_02293b18
        .extern func_0209e450
        .extern func_0209e4f8
        .extern func_ov004_021fe828
        .global func_ov004_021e3f60
        .arm
func_ov004_021e3f60:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r4, #0x0
    ldrh r5, [r0]
    strh r4, [r0]
    bl func_0209e4f8
    cmp r0, #0x8000
    beq .L_2c
    bl func_0209e450
    mov r4, r0
.L_2c:
    ldr r2, _LIT0
    ldr r1, _LIT1
    ldrh r0, [r2]
    ldr r3, _LIT2
    mov r0, #0x0
    strh r5, [r2]
    ldr r2, [r1]
    ldrsb r1, [r2, #0x8]
    ldr r2, [r2]
    add r1, r3, r1, lsl #0x2
    ldrb r1, [r4, r1]
    bl func_ov004_021fe828
    ldr r0, _LIT3
    ldr r2, _LIT1
    ldrh r3, [r0, #0x2]
    ldr r1, [r2]
    ldrh ip, [r0]
    ldr lr, [r1]
    ldr r0, _LIT4
    ldr r4, [lr]
    ldr r1, _LIT5
    and r3, r3, #0xff
    and r1, r4, r1
    and r4, ip, r0
    orr r0, r1, r3
    orr r0, r0, r4, lsl #0x10
    str r0, [lr]
    ldr r0, [r2]
    ldr r1, [r0]
    ldrh r0, [r1, #0x4]
    bic r0, r0, #0xc00
    orr r0, r0, #0x800
    strh r0, [r1, #0x4]
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word 0x04000208
_LIT1: .word data_ov004_02293b18
_LIT2: .word data_ov004_02208ffc
_LIT3: .word data_ov004_02208ff8
_LIT4: .word 0x000001ff
_LIT5: .word 0xfe00ff00
