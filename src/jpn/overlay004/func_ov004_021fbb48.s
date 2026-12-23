; func_ov004_021fbb48 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a08
        .extern func_0209ef7c
        .extern func_ov004_021fbae8
        .extern func_ov004_021fc9b0
        .extern func_ov004_021fc9d0
        .global func_ov004_021fbb48
        .arm
func_ov004_021fbb48:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x3
    bl func_ov004_021fc9d0
    ldr r0, _LIT0
    ldr r1, _LIT1
    ldr r0, [r0]
    mov r2, #0x2
    add r0, r0, #0x80
    bl func_0209ef7c
    cmp r0, #0x2
    addeq sp, sp, #0x4
    moveq r0, #0x1
    ldmeqia sp!, {pc}
    bl func_ov004_021fc9b0
    mov r0, #0xa
    bl func_ov004_021fc9d0
    mov r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a08
_LIT1: .word func_ov004_021fbae8
