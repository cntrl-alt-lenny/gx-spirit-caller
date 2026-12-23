; func_ov004_021f6c08 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021e347c
        .extern func_ov004_021f6e6c
        .extern func_ov004_021ffb10
        .global func_ov004_021f6c08
        .arm
func_ov004_021f6c08:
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
    bl func_ov004_021f6e6c
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021e347c
    add sp, sp, #0x4
    ldmia sp!, {pc}
