; func_ov004_021f29e4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e7958
        .extern func_ov004_021f29b0
        .extern func_ov004_021fa898
        .extern func_ov004_021fed24
        .global func_ov004_021f29e4
        .arm
func_ov004_021f29e4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov ip, #0x0
    mov r0, #0x44
    mov r1, #0x5
    mov r2, #0x1
    mvn r3, #0x0
    str ip, [sp]
    bl func_ov004_021fa898
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f29b0
