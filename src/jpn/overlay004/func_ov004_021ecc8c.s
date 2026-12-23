; func_ov004_021ecc8c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293954
        .global func_ov004_021ecc8c
        .arm
func_ov004_021ecc8c:
    stmdb sp!, {r4, lr}
    ldr r3, _LIT0
    ldr lr, [r3]
    ldrb r2, [lr, #0x51]
    cmp r0, r2
    ldmgeia sp!, {r4, pc}
    mov r2, #0x2a
    mul r2, r0, r2
    ldr r0, [lr]
    add r4, lr, r1, lsl #0x2
    add r0, r0, r2
    ldrb ip, [r0, #0x28]
    ldr r4, [r4, #0x10]
    mov r0, #0x400
    add ip, lr, ip, lsl #0x1
    ldrh lr, [r4, #0x4]
    rsb r0, r0, #0x0
    ldrh ip, [ip, #0x42]
    and lr, lr, r0
    orr ip, lr, ip
    strh ip, [r4, #0x4]
    ldr lr, [r3]
    ldr r3, [lr]
    add ip, lr, r1, lsl #0x2
    add r1, r3, r2
    ldrh r1, [r1, #0x26]
    ldr r3, [ip, #0x24]
    add r1, lr, r1, lsl #0x1
    ldrh r2, [r3, #0x4]
    ldrh r1, [r1, #0x48]
    and r0, r2, r0
    orr r0, r0, r1
    strh r0, [r3, #0x4]
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293954
