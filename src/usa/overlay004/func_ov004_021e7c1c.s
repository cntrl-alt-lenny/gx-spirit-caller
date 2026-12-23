; func_ov004_021e7c1c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022938d0
        .extern data_ov004_022938d4
        .extern data_ov004_022938dc
        .extern func_0209372c
        .extern func_ov004_021e7744
        .extern func_ov004_021e7754
        .extern func_ov004_021e77ac
        .extern func_ov004_021e7ac8
        .extern func_ov004_021e7b98
        .extern func_ov004_021e8598
        .extern func_ov004_021f89dc
        .extern func_ov004_021ff7f8
        .extern func_ov004_021ffde4
        .extern func_ov004_0220051c
        .extern func_ov004_0220091c
        .global func_ov004_021e7c1c
        .arm
func_ov004_021e7c1c:
    stmdb sp!, {r4, r5, r6, lr}
    ldr r3, _LIT0
    str r0, [r3]
    mov r0, r1
    mov r1, r2
    bl func_ov004_021e7b98
    cmp r0, #0x0
    mvneq r0, #0x0
    ldmeqia sp!, {r4, r5, r6, pc}
    ldr r0, _LIT1
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021e7ac8
    bl func_ov004_021e77ac
    bl func_ov004_021f89dc
    ldr r0, _LIT2
    bl func_ov004_021e7744
    ldr r5, _LIT3
    ldr r4, _LIT1
    mov r6, #0x0
.L_50:
    bl func_ov004_021ffde4
    ldr r0, [r5]
    blx r0
    mov r0, r6
    bl func_ov004_0220091c
    bl func_ov004_021ff7f8
    bl func_ov004_0220051c
    bl func_0209372c
    ldrb r0, [r4]
    cmp r0, #0x0
    beq .L_50
    bl func_ov004_021e7754
    mov r0, #0x0
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_022938d4
_LIT1: .word data_ov004_022938d0
_LIT2: .word func_ov004_021e8598
_LIT3: .word data_ov004_022938dc
