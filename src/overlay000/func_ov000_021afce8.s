; func_ov000_021afce8 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_ov000_021ab5d8
        .extern func_ov000_021ab688
        .global func_ov000_021afce8
        .arm
func_ov000_021afce8:
    stmdb sp!, {r3, lr}
    mov r0, #0x1
    mov r1, #0x4
    mov r2, #0x33
    bl func_ov000_021ab5d8
    mov r0, #0x1
    mov r1, #0xe
    mov r2, #0x2
    bl func_ov000_021ab688
    ldmia sp!, {r3, pc}
