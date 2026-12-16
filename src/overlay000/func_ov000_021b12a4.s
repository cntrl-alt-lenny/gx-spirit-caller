; func_ov000_021b12a4 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_021040ac
        .extern data_ov000_021c7c40
        .extern data_ov000_021c7c8c
        .extern data_ov000_021c8c40
        .extern func_ov000_021adc30
        .extern func_ov000_021ae474
        .extern func_ov000_021b06fc
        .extern func_ov000_021b1268
        .global func_ov000_021b12a4
        .arm
func_ov000_021b12a4:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x10
    ldr r1, _LIT0
    mov r2, #0x0
    movs r5, r0
    str r2, [r1, #0x4c]
    ldr r0, _LIT1
    str r2, [r1, #0x50]
    ldr r4, _LIT2
    str r2, [r0, #0xf8c]
    addeq sp, sp, #0x10
    ldmeqia sp!, {r4, r5, r6, r7, r8, pc}
    bl func_ov000_021b1268
    add lr, r4, #0x1000
    ldr r0, [lr, #0xf78]
    mov ip, #0x0
    ldr r2, [lr, #0xf74]
    bic r0, r0, #0xff
    ldr r1, [lr, #0xf7c]
    bic r2, r2, #0x80000
    bic r8, r2, #0x100000
    bic r7, r1, #0xff000
    bic r0, r0, #0xff0000
    orr r6, r0, #0x100000
    add r0, sp, #0xc
    add r1, sp, #0x8
    add r2, sp, #0x4
    add r3, sp, #0x0
    str r5, [lr, #0xf54]
    str r8, [lr, #0xf74]
    str ip, [lr, #0xf58]
    str ip, [lr, #0xf5c]
    str ip, [lr, #0xf6c]
    str r7, [lr, #0xf7c]
    str r6, [lr, #0xf78]
    bl func_ov000_021b06fc
    add r1, r4, #0x1000
    ldr r4, [r1, #0xf80]
    ldr r3, [sp, #0x8]
    ldr r2, [sp, #0x4]
    ldr r0, [sp]
    bic r4, r4, #0xff
    and r3, r3, #0xff
    orr r3, r4, r3
    ldr ip, [r1, #0xf7c]
    ldr r5, [sp, #0xc]
    bic r3, r3, #0xff00
    mov r2, r2, lsl #0x18
    orr r2, r3, r2, lsr #0x10
    bic r4, ip, #0xff00000
    mov r3, r5, lsl #0x18
    orr r3, r4, r3, lsr #0x4
    bic r2, r2, #0xff0000
    mov r0, r0, lsl #0x18
    orr r2, r2, r0, lsr #0x8
    ldr r0, _LIT3
    str r3, [r1, #0xf7c]
    str r2, [r1, #0xf80]
    ldr r2, [r0, #0xb7c]
    mov r0, #0x9
    str r2, [r1, #0xf88]
    bl func_ov000_021adc30
    bl func_ov000_021ae474
    add sp, sp, #0x10
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov000_021c7c40
_LIT1: .word data_ov000_021c8c40
_LIT2: .word data_ov000_021c7c8c
_LIT3: .word data_021040ac
