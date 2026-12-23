; func_ov004_021f57cc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939a8
        .extern func_0203caf0
        .extern func_02043a1c
        .extern func_02094688
        .extern func_ov004_021e2ddc
        .extern func_ov004_021e7730
        .extern func_ov004_021e7744
        .extern func_ov004_021eff0c
        .extern func_ov004_021f5e40
        .extern func_ov004_021f8038
        .extern func_ov004_021fed98
        .extern func_ov004_021ff5d4
        .global func_ov004_021f57cc
        .arm
func_ov004_021f57cc:
    stmdb sp!, {r4, lr}
    bl func_ov004_021f8038
    mov r4, r0
    bl func_0203caf0
    cmp r0, #0x0
    ldmeqia sp!, {r4, pc}
    bl func_02043a1c
    add r1, r4, #0xf0
    mov r2, #0xe
    bl func_02094688
    bl func_02043a1c
    add r1, r4, #0x1f0
    mov r2, #0xe
    bl func_02094688
    bl func_ov004_021e2ddc
    mov r0, #0x0
    bl func_ov004_021fed98
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff5d4
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_78
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7730
    ldr r0, _LIT1
    bl func_ov004_021e7744
    ldmia sp!, {r4, pc}
.L_78:
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7730
    ldr r0, _LIT2
    bl func_ov004_021e7744
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022939a8
_LIT1: .word func_ov004_021eff0c
_LIT2: .word func_ov004_021f5e40
