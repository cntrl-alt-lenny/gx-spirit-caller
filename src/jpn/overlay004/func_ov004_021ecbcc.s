; func_ov004_021ecbcc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293950
        .extern data_ov004_02293954
        .extern func_0208bca0
        .global func_ov004_021ecbcc
        .arm
func_ov004_021ecbcc:
    stmdb sp!, {r4, r5, r6, lr}
    ldr r0, _LIT0
    mov r1, #0x1c
    ldrh r0, [r0]
    bl func_0208bca0
    ldr r1, _LIT1
    rsb r2, r0, #0x36
    ldr r0, [r1]
    ldrb r1, [r0, #0x51]
    mov r0, #0x0
    cmp r1, #0x5
    movgt r1, #0x5
    cmp r1, #0x0
    ble .L_a0
    ldr ip, _LIT1
    ldr r3, _LIT2
.L_40:
    ldr r5, [ip]
    sub r4, r2, #0x2
    add r5, r5, r0, lsl #0x2
    ldr r6, [r5, #0x10]
    add lr, r2, #0x1
    ldr r5, [r6]
    and r4, r4, #0xff
    and r5, r5, r3
    orr r4, r5, r4
    orr r4, r4, #0xb30000
    str r4, [r6]
    ldr r4, [ip]
    and lr, lr, #0xff
    add r4, r4, r0, lsl #0x2
    ldr r5, [r4, #0x24]
    add r0, r0, #0x1
    ldr r4, [r5]
    cmp r0, r1
    and r4, r4, r3
    orr r4, r4, lr
    orr r4, r4, #0xd20000
    str r4, [r5]
    add r2, r2, #0x1c
    blt .L_40
.L_a0:
    ldr r0, _LIT1
    mov r1, #0x1
    ldr r0, [r0]
    strb r1, [r0, #0x56]
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_02293950
_LIT1: .word data_ov004_02293954
_LIT2: .word 0xfe00ff00
