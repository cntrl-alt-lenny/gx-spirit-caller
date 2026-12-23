; func_ov004_021ec0dc - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0229393c
        .extern data_ov004_02293944
        .extern func_ov004_021e340c
        .extern func_ov004_021e7494
        .extern func_ov004_021e7744
        .extern func_ov004_021ebdd8
        .extern func_ov004_021ebe5c
        .extern func_ov004_021ec060
        .extern func_ov004_021ec090
        .extern func_ov004_021ec094
        .extern func_ov004_021f8924
        .extern func_ov004_021f8988
        .extern func_ov004_021fa638
        .extern func_ov004_02200840
        .global func_ov004_021ec0dc
        .arm
func_ov004_021ec0dc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ec094
    bl func_ov004_021ec090
    bl func_ov004_021ec060
    bl func_ov004_021e7494
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    cmp r0, #0x1
    beq .L_3c
    cmp r0, #0x2
    beq .L_70
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_3c:
    ldr r0, _LIT0
    ldr r2, _LIT1
    ldr r1, [r0]
    mov r0, #0x1
    strb r0, [r2]
    bl func_ov004_02200840
    ldr r1, _LIT0
    mov r2, #0x0
    ldr r0, _LIT2
    str r2, [r1]
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_70:
    bl func_ov004_021f8924
    mov r1, #0x1
    mov ip, #0x0
    mov r2, r1
    mov r0, #0xc
    mvn r3, #0x0
    str ip, [sp]
    bl func_ov004_021fa638
    mov r0, #0x9
    bl func_ov004_021f8988
    bl func_ov004_021e340c
    ldr r1, _LIT0
    mov r0, #0x1
    ldr r1, [r1]
    bl func_ov004_02200840
    ldr r1, _LIT0
    mov r2, #0x0
    ldr r0, _LIT3
    str r2, [r1]
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293944
_LIT1: .word data_ov004_0229393c
_LIT2: .word func_ov004_021ebdd8
_LIT3: .word func_ov004_021ebe5c
