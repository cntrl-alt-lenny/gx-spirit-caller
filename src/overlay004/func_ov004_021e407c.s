; func_ov004_021e407c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02208ff8
        .extern data_ov004_02208ffc
        .extern data_ov004_02293b18
        .extern func_ov004_021e3f60
        .extern func_ov004_021fe7f0
        .extern func_ov004_021ff9a0
        .extern func_ov004_02200b60
        .global func_ov004_021e407c
        .arm
func_ov004_021e407c:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    cmp r0, #0x0
    ldmneia sp!, {r4, pc}
    mov r0, #0xc
    mov r1, #0x4
    bl func_ov004_021ff9a0
    ldr r1, _LIT0
    ldr r2, _LIT1
    str r0, [r1]
    strb r4, [r0, #0x8]
    ldrb r1, [r2, r4, lsl #0x2]
    mov r0, #0x0
    bl func_ov004_021fe7f0
    ldr r3, _LIT0
    ldr r2, _LIT2
    ldr r4, [r3]
    ldr r1, _LIT3
    str r0, [r4]
    ldr r4, [r3]
    ldrh r0, [r2, #0x2]
    ldr r4, [r4]
    ldrh lr, [r2]
    ldr ip, [r4]
    and r2, r0, #0xff
    and r1, ip, r1
    ldr r0, _LIT4
    orr r1, r1, r2
    and r0, lr, r0
    orr r0, r1, r0, lsl #0x10
    str r0, [r4]
    ldr r1, [r3]
    mov r0, #0x0
    ldr lr, [r1]
    ldr r1, _LIT5
    ldrh ip, [lr, #0x4]
    mov r2, r0
    mov r3, #0x78
    bic ip, ip, #0xc00
    orr ip, ip, #0x800
    strh ip, [lr, #0x4]
    bl func_ov004_02200b60
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x4]
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293b18
_LIT1: .word data_ov004_02208ffc
_LIT2: .word data_ov004_02208ff8
_LIT3: .word 0xfe00ff00
_LIT4: .word 0x000001ff
_LIT5: .word func_ov004_021e3f60
