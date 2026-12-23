; func_ov004_021eb8f0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e7958
        .extern func_ov004_021eb874
        .extern func_ov004_021fa838
        .global func_ov004_021eb8f0
        .arm
func_ov004_021eb8f0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fa838
    mvn r1, #0x1
    cmp r0, r1
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021eb874
