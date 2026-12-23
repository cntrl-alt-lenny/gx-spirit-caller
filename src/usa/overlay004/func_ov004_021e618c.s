; func_ov004_021e618c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02209118
        .extern data_ov004_0220911a
        .extern data_ov004_022938c0
        .extern func_ov004_021fdf50
        .extern func_ov004_021fdfc4
        .extern func_ov004_021fe218
        .extern func_ov004_021fe5c8
        .global func_ov004_021e618c
        .arm
func_ov004_021e618c:
    stmdb sp!, {r4, lr}
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrsb r0, [r1, #0x63]
    cmp r0, #0xb
    movle r4, #0x44
    ldr r0, [r1, #0x58]
    movgt r4, #0x45
    mov r1, #0x0
    bl func_ov004_021fe218
    mov r2, r0
    mov r1, r4
    mov r0, #0x0
    bl func_ov004_021fe5c8
    ldr r0, _LIT0
    mvn r1, #0x0
    ldr r0, [r0]
    mov r2, #0x2
    ldr r0, [r0, #0x58]
    bl func_ov004_021fdf50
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
    bl func_ov004_021fdfc4
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022938c0
_LIT1: .word data_ov004_02209118
_LIT2: .word data_ov004_0220911a
