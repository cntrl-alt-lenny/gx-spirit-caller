; func_ov000_021b1dac - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_020085c4
        .global func_ov000_021b1dac
        .arm
func_ov000_021b1dac:
    stmdb sp!, {r3, lr}
    ldr r0, [r0]
    bl func_020085c4
    mov r0, #0x1
    ldmia sp!, {r3, pc}
