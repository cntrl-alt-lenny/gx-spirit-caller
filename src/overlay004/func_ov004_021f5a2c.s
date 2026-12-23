; func_ov004_021f5a2c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c08
        .extern func_0203cb40
        .extern func_02043a6c
        .extern func_02094688
        .extern func_ov004_021e2ff0
        .extern func_ov004_021e7944
        .extern func_ov004_021e7958
        .extern func_ov004_021f016c
        .extern func_ov004_021f60a0
        .extern func_ov004_021f8298
        .extern func_ov004_021feff8
        .extern func_ov004_021ff834
        .global func_ov004_021f5a2c
        .arm
func_ov004_021f5a2c:
    stmdb sp!, {r4, lr}
    bl func_ov004_021f8298
    mov r4, r0
    bl func_0203cb40
    cmp r0, #0x0
    ldmeqia sp!, {r4, pc}
    bl func_02043a6c
    add r1, r4, #0xf0
    mov r2, #0xe
    bl func_02094688
    bl func_02043a6c
    add r1, r4, #0x1f0
    mov r2, #0xe
    bl func_02094688
    bl func_ov004_021e2ff0
    mov r0, #0x0
    bl func_ov004_021feff8
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff834
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_78
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT1
    bl func_ov004_021e7958
    ldmia sp!, {r4, pc}
.L_78:
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT2
    bl func_ov004_021e7958
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293c08
_LIT1: .word func_ov004_021f016c
_LIT2: .word func_ov004_021f60a0
