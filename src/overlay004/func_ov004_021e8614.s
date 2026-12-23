; func_ov004_021e8614 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b5c
        .extern func_ov004_021e3da0
        .extern func_ov004_021e3ec4
        .extern func_ov004_021e7884
        .extern func_ov004_021e7f24
        .extern func_ov004_021e7fb4
        .extern func_ov004_021f8b14
        .extern func_ov004_021fe8bc
        .extern func_ov004_021fed24
        .extern func_ov004_02200a3c
        .global func_ov004_021e8614
        .arm
func_ov004_021e8614:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_02200a3c
    mov r0, #0x1
    mov r1, #0x0
    bl func_ov004_02200a3c
    mov r0, #0x1
    bl func_ov004_021fe8bc
    mov r0, #0x0
    bl func_ov004_021fe8bc
    bl func_ov004_021e3ec4
    bl func_ov004_021e3da0
    ldr r0, _LIT0
    ldr r0, [r0]
    bl func_ov004_021e7f24
    bl func_ov004_021e7fb4
    bl func_ov004_021f8b14
    bl func_ov004_021e7884
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b5c
