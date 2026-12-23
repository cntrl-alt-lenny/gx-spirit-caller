; func_ov004_021e8394 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938f8
        .extern func_02091680
        .extern func_02093b08
        .extern func_ov004_021df02c
        .extern func_ov004_021e824c
        .extern func_ov004_021e8258
        .extern func_ov004_021e8268
        .extern func_ov004_021ff71c
        .global func_ov004_021e8394
        .arm
func_ov004_021e8394:
    stmdb sp!, {lr}
    sub sp, sp, #0xc
    mov r0, #0xc
    mvn r1, #0x3
    bl func_ov004_021ff71c
    ldr r1, _LIT0
    ldr ip, _LIT1
    str r0, [r1]
    ldr r2, _LIT2
    ldr r3, _LIT3
    str ip, [sp]
    mov ip, #0x800
    mov r0, #0xf
    mov r1, #0x40
    str ip, [sp, #0x4]
    bl func_ov004_021df02c
    cmp r0, #0x1
    beq .L_4c
    bl func_02093b08
.L_4c:
    mov r0, #0xa
    bl func_02091680
    add sp, sp, #0xc
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022938f8
_LIT1: .word func_ov004_021e824c
_LIT2: .word func_ov004_021e8268
_LIT3: .word func_ov004_021e8258
