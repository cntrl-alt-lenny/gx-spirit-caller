; func_ov004_021fdc64 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a10
        .extern func_0209bf00
        .extern func_0209bf20
        .global func_ov004_021fdc64
        .arm
func_ov004_021fdc64:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    cmp r1, #0x1
    beq .L_5c
    cmp r1, #0x9
    beq .L_24
    cmp r1, #0xa
    beq .L_40
    b .L_68
.L_24:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrh r0, [r0, #0xe4]
    bl func_0209bf20
    add sp, sp, #0x4
    mov r0, #0x0
    ldmia sp!, {pc}
.L_40:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrh r0, [r0, #0xe4]
    bl func_0209bf00
    add sp, sp, #0x4
    mov r0, #0x0
    ldmia sp!, {pc}
.L_5c:
    add sp, sp, #0x4
    mov r0, #0x4
    ldmia sp!, {pc}
.L_68:
    mov r0, #0x8
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a10
