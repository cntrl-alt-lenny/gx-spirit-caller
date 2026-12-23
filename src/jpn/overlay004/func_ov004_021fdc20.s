; func_ov004_021fdc20 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_0209ca74
        .extern func_ov004_021fdc10
        .global func_ov004_021fdc20
        .arm
func_ov004_021fdc20:
    stmdb sp!, {lr}
    sub sp, sp, #0xc
    ldr ip, _LIT0
    str ip, [sp]
    str r0, [sp, #0x4]
    mov ip, #0x1
    str ip, [sp, #0x8]
    ldr r0, [r0, #0x28]
    mov ip, r1
    add r1, r2, r0
    mov r2, ip
    mvn r0, #0x0
    bl func_0209ca74
    mov r0, #0x6
    add sp, sp, #0xc
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021fdc10
