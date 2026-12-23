; func_ov004_021e85a8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b58
        .extern func_02091768
        .extern func_02093bfc
        .extern func_ov004_021df240
        .extern func_ov004_021e8460
        .extern func_ov004_021e846c
        .extern func_ov004_021e847c
        .extern func_ov004_021ff97c
        .global func_ov004_021e85a8
        .arm
func_ov004_021e85a8:
    stmdb sp!, {lr}
    sub sp, sp, #0xc
    mov r0, #0xc
    mvn r1, #0x3
    bl func_ov004_021ff97c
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
    bl func_ov004_021df240
    cmp r0, #0x1
    beq .L_4c
    bl func_02093bfc
.L_4c:
    mov r0, #0xa
    bl func_02091768
    add sp, sp, #0xc
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b58
_LIT1: .word func_ov004_021e8460
_LIT2: .word func_ov004_021e847c
_LIT3: .word func_ov004_021e846c
