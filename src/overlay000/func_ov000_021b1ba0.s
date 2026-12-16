; func_ov000_021b1ba0 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_ov011_021cdc68
        .global func_ov000_021b1ba0
        .arm
func_ov000_021b1ba0:
    stmdb sp!, {r3, lr}
    bl func_ov011_021cdc68
    mov r0, #0x1
    ldmia sp!, {r3, pc}
