; func_ov004_021e8368 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938f8
        .extern func_02093b08
        .extern func_ov004_021def74
        .extern func_ov004_021ff6cc
        .global func_ov004_021e8368
        .arm
func_ov004_021e8368:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021def74
    cmp r0, #0x1
    beq .L_18
    bl func_02093b08
.L_18:
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022938f8
