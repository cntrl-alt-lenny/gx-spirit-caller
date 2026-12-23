; func_ov004_021e7cb4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .global func_ov004_021e7cb4
        .arm
func_ov004_021e7cb4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr ip, _LIT0
    ldr lr, [r0]
    and r1, r1, ip
    ldr ip, [r0, #0x4]
    ldr r0, [lr, r1, lsl #0x2]
    cmp r2, #0x0
    add r0, ip, r0
    addge r3, r3, #0x30
    movge r1, r2, lsl #0x1
    strgeh r3, [r0, r1]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word 0x0000ffff
