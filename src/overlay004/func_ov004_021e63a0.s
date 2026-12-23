; func_ov004_021e63a0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209378
        .extern data_ov004_0220937a
        .extern data_ov004_02293b20
        .extern func_ov004_021fe1b0
        .extern func_ov004_021fe224
        .extern func_ov004_021fe478
        .extern func_ov004_021fe828
        .global func_ov004_021e63a0
        .arm
func_ov004_021e63a0:
    stmdb sp!, {r4, lr}
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrsb r0, [r1, #0x63]
    cmp r0, #0xb
    movle r4, #0x44
    ldr r0, [r1, #0x58]
    movgt r4, #0x45
    mov r1, #0x0
    bl func_ov004_021fe478
    mov r2, r0
    mov r1, r4
    mov r0, #0x0
    bl func_ov004_021fe828
    ldr r0, _LIT0
    mvn r1, #0x0
    ldr r0, [r0]
    mov r2, #0x2
    ldr r0, [r0, #0x58]
    bl func_ov004_021fe1b0
    ldr r0, _LIT0
    ldr r2, _LIT1
    ldr r0, [r0]
    ldr r3, _LIT2
    ldrsb ip, [r0, #0x63]
    ldr r0, [r0, #0x58]
    mvn r1, #0x0
    mov ip, ip, lsl #0x2
    ldrh r2, [r2, ip]
    ldrh r3, [r3, ip]
    bl func_ov004_021fe224
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293b20
_LIT1: .word data_ov004_02209378
_LIT2: .word data_ov004_0220937a
