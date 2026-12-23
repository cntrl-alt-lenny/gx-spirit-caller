; func_ov004_021e3e68 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02208d98
        .extern data_ov004_02208d9c
        .extern data_ov004_022938b8
        .extern func_ov004_021e3d4c
        .extern func_ov004_021fe590
        .extern func_ov004_021ff740
        .extern func_ov004_02200900
        .global func_ov004_021e3e68
        .arm
func_ov004_021e3e68:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    cmp r0, #0x0
    ldmneia sp!, {r4, pc}
    mov r0, #0xc
    mov r1, #0x4
    bl func_ov004_021ff740
    ldr r1, _LIT0
    ldr r2, _LIT1
    str r0, [r1]
    strb r4, [r0, #0x8]
    ldrb r1, [r2, r4, lsl #0x2]
    mov r0, #0x0
    bl func_ov004_021fe590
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
    bl func_ov004_02200900
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x4]
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022938b8
_LIT1: .word data_ov004_02208d9c
_LIT2: .word data_ov004_02208d98
_LIT3: .word 0xfe00ff00
_LIT4: .word 0x000001ff
_LIT5: .word func_ov004_021e3d4c
