; func_ov000_021b1dc0 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern OS_Halt
        .global func_ov000_021b1dc0
        .arm
func_ov000_021b1dc0:
    stmdb sp!, {r3, lr}
    bl OS_Halt
    mov r0, #0x1
    ldmia sp!, {r3, pc}
