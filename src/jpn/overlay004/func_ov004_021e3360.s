; func_ov004_021e3360 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02208d08
        .extern data_ov004_02208d10
        .extern data_ov004_02208d18
        .extern data_ov004_02208d30
        .extern data_ov004_02293868
        .extern func_ov004_021fdfc4
        .global func_ov004_021e3360
        .arm
func_ov004_021e3360:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, lr}
    ldr r2, _LIT0
    ldr r3, _LIT1
    ldr r6, [r2]
    ldr r2, _LIT2
    ldrb r4, [r6, #0x17]
    ldrh r2, [r2, #0x2]
    ldr r1, _LIT3
    ldrb r8, [r3, r4]
    mov r3, r0
    add r5, r3, r2
    ldrh r4, [r1, #0x2]
    ldrh r2, [r1]
    ldr r0, [r6, #0x8]
    mvn r1, #0x0
    sub r7, r5, r4
    bl func_ov004_021fdfc4
    mov r6, #0x0
    cmp r8, #0x0
    ldmleia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
    ldr r9, _LIT0
    ldr r4, _LIT4
    ldr sl, _LIT2
    mvn r5, #0x0
.L_60:
    ldr r0, [r9]
    mov r1, r5
    ldrb r2, [r0, #0x17]
    ldr r0, [r0, r6, lsl #0x2]
    mov r3, r7
    add r2, r4, r2, lsl #0x1
    ldrb r2, [r6, r2]
    mov r2, r2, lsl #0x2
    ldrh r2, [sl, r2]
    bl func_ov004_021fdfc4
    add r6, r6, #0x1
    cmp r6, r8
    blt .L_60
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
_LIT0: .word data_ov004_02293868
_LIT1: .word data_ov004_02208d10
_LIT2: .word data_ov004_02208d18
_LIT3: .word data_ov004_02208d08
_LIT4: .word data_ov004_02208d30
