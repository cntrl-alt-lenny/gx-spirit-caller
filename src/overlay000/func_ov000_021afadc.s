; func_ov000_021afadc - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c758c
        .extern data_ov000_021c7594
        .extern func_ov000_021af7d0
        .global func_ov000_021afadc
        .arm
func_ov000_021afadc:
    stmdb sp!, {r3, r4, r5, lr}
    ldr ip, _LIT0
    ldr r4, _LIT1
    ldr r5, [ip, #0x20]
    str r5, [sp]
    bl func_ov000_021af7d0
    add r5, r5, #0x2000
    cmp r5, #0xff000
    subgt r5, r5, #0xff000
    str r5, [r4, #0x18]
    ldmia sp!, {r3, r4, r5, pc}
_LIT0: .word data_ov000_021c758c
_LIT1: .word data_ov000_021c7594
