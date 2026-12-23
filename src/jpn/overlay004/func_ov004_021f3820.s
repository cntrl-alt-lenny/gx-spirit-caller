; func_ov004_021f3820 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021e347c
        .extern func_ov004_021f3a98
        .extern func_ov004_021ffb10
        .global func_ov004_021f3820
        .arm
func_ov004_021f3820:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x2
    bl func_ov004_021ffb10
    cmp r0, #0x0
    beq .L_28
    mov r0, #0x0
    bl func_ov004_021e347c
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_28:
    bl func_ov004_021f3a98
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021e347c
    add sp, sp, #0x4
    ldmia sp!, {pc}
