; func_ov004_021f8048 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939d0
        .extern func_02094500
        .extern func_02094688
        .extern func_ov004_021f8278
        .global func_ov004_021f8048
        .arm
func_ov004_021f8048:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r5, r0
    ldr r0, [r1]
    mov r1, #0x0
    add r4, r0, #0x400
    mov r0, r4
    mov r2, #0xef
    bl func_02094500
    mov r0, r5
    add r1, r4, #0xd1
    mov r2, #0x5
    bl func_02094688
    add r0, r5, #0x6
    add r1, r4, #0xd6
    mov r2, #0x5
    bl func_02094688
    add r0, r5, #0xc
    add r1, r4, #0xdb
    mov r2, #0x5
    bl func_02094688
    add r0, r5, #0x12
    add r1, r4, #0xe0
    mov r2, #0x5
    bl func_02094688
    add r0, r5, #0x18
    add r1, r4, #0x60
    mov r2, #0x20
    bl func_02094688
    add r0, r5, #0x39
    add r1, r4, #0x80
    mov r2, #0xd
    bl func_02094688
    add r0, r5, #0x47
    add r1, r4, #0x90
    mov r2, #0xd
    bl func_02094688
    add r0, r5, #0x55
    add r1, r4, #0xa0
    mov r2, #0xd
    bl func_02094688
    add r0, r5, #0x63
    add r1, r4, #0xb0
    mov r2, #0xd
    bl func_02094688
    add r0, r5, #0x71
    add r1, r4, #0x40
    mov r2, #0x20
    bl func_02094688
    ldrb r1, [r4, #0xe6]
    mov r3, #0x1
    add r0, r4, #0xf0
    bic r1, r1, #0x3
    orr r1, r1, #0x2
    strb r1, [r4, #0xe6]
    ldrb ip, [r4, #0xe6]
    mov r1, #0x0
    mov r2, #0x4
    bic ip, ip, #0xfc
    strb ip, [r4, #0xe6]
    strb r3, [r4, #0xe7]
    bl func_02094500
    mov r0, #0x1
    strb r0, [r4, #0xf5]
    strb r0, [r4, #0xf6]
    bl func_ov004_021f8278
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_022939d0
