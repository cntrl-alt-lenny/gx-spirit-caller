; func_ov004_021e8280 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_02093b08
        .extern func_ov004_021def1c
        .extern func_ov004_021f8160
        .global func_ov004_021e8280
        .arm
func_ov004_021e8280:
    stmdb sp!, {lr}
    sub sp, sp, #0xec
    add r0, sp, #0x0
    bl func_ov004_021def1c
    cmp r0, #0x1
    beq .L_1c
    bl func_02093b08
.L_1c:
    add r0, sp, #0x0
    bl func_ov004_021f8160
    add sp, sp, #0xec
    ldmia sp!, {pc}
