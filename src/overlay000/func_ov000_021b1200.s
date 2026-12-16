; func_ov000_021b1200 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern Fill32
        .extern data_02104f4c
        .extern data_ov000_021c7c44
        .extern data_ov000_021c7c50
        .extern data_ov000_021c7c8c
        .extern data_ov000_021c8c40
        .extern func_0202adf8
        .extern func_0202c24c
        .extern func_ov000_021b2220
        .extern func_ov000_021b3230
        .global func_ov000_021b1200
        .arm
func_ov000_021b1200:
    stmdb sp!, {r3, lr}
    ldr r1, _LIT0
    ldr r2, _LIT1
    mov r0, #0x0
    bl Fill32
    ldr r0, _LIT2
    ldr r0, [r0, #0x4]
    mov r0, r0, lsl #0x1d
    mov r0, r0, lsr #0x1d
    bl func_ov000_021b3230
    bl func_ov000_021b2220
    ldr r0, _LIT3
    bl func_0202adf8
    ldr r0, _LIT4
    bl func_0202c24c
    ldr r0, _LIT5
    ldr r1, [r0, #0xfc0]
    orr r1, r1, #0x80000
    str r1, [r0, #0xfc0]
    ldmia sp!, {r3, pc}
_LIT0: .word data_ov000_021c7c8c
_LIT1: .word 0x00001f8c
_LIT2: .word data_02104f4c
_LIT3: .word data_ov000_021c7c50
_LIT4: .word data_ov000_021c7c44
_LIT5: .word data_ov000_021c8c40
