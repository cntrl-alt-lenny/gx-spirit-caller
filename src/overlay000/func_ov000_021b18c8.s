; func_ov000_021b18c8 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c7c8c
        .extern data_ov000_021c8c40
        .extern func_02037208
        .extern func_ov000_021b1888
        .global func_ov000_021b18c8
        .arm
func_ov000_021b18c8:
    stmdb sp!, {r3, r4, r5, lr}
    ldr r1, _LIT0
    mov r5, r0
    ldr r0, [r1, #0xfbc]
    ldr r4, _LIT1
    cmp r0, r5
    ldmeqia sp!, {r3, r4, r5, pc}
    bl func_ov000_021b1888
    mov r0, r5
    mvn r1, #0x0
    mov r2, #0x0
    mov r3, #0x1
    bl func_02037208
    add r0, r4, #0x1000
    str r5, [r0, #0xf70]
    ldmia sp!, {r3, r4, r5, pc}
_LIT0: .word data_ov000_021c8c40
_LIT1: .word data_ov000_021c7c8c
