; func_ov004_021f0944 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209614
        .extern data_ov004_02293bd0
        .extern data_ov004_02293bd4
        .extern func_0208bd88
        .extern func_0208bde0
        .global func_ov004_021f0944
        .arm
func_ov004_021f0944:
    stmdb sp!, {r4, lr}
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x44]
    cmp r0, #0x0
    ldmeqia sp!, {r4, pc}
    ldr r0, _LIT1
    mov r1, #0x1d
    ldrh r0, [r0]
    bl func_0208bde0
    ldr r1, _LIT1
    mov r4, r0
    ldrh r0, [r1]
    mov r1, #0x1d
    bl func_0208bd88
    ldr r1, _LIT2
    sub ip, r0, #0x33
    ldr r2, _LIT3
    and r3, r1, ip, lsl #0x10
    ldr r0, _LIT4
    str r3, [r2]
    ldrb r3, [r0, r4]
    ldr r2, _LIT5
    ldr r0, _LIT0
    add r3, ip, r3
    and r1, r1, r3, lsl #0x10
    str r1, [r2]
    ldr r0, [r0]
    mov r1, #0x0
    strb r1, [r0, #0x44]
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293bd4
_LIT1: .word data_ov004_02293bd0
_LIT2: .word 0x01ff0000
_LIT3: .word 0x04000010
_LIT4: .word data_ov004_02209614
_LIT5: .word 0x04000018
