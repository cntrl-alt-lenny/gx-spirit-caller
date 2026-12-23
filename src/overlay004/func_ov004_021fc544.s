; func_ov004_021fc544 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220b3f0
        .extern data_ov004_02293c64
        .extern func_ov004_021fbaa4
        .extern func_ov004_021fc510
        .extern func_ov004_021fcc10
        .global func_ov004_021fc544
        .arm
func_ov004_021fc544:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldrh r0, [r0, #0x2]
    cmp r0, #0x0
    beq .L_24
    bl func_ov004_021fcc10
    bl func_ov004_021fbaa4
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_24:
    bl func_ov004_021fc510
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    ldr r2, [r0]
    cmp r2, #0x0
    beq .L_50
    ldr r1, _LIT1
    mov r0, #0x8000000
    blx r2
.L_50:
    bl func_ov004_021fbaa4
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c64
_LIT1: .word data_ov004_0220b3f0
