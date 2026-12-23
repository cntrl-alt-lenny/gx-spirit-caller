; func_ov004_021f4e50 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293994
        .extern func_ov004_021e3620
        .extern func_ov004_021e38ac
        .extern func_ov004_021e3c54
        .extern func_ov004_021e7744
        .extern func_ov004_021f4598
        .extern func_ov004_021f4bc0
        .extern func_ov004_021f4c1c
        .extern func_ov004_021f4d38
        .extern func_ov004_021ff71c
        .global func_ov004_021f4e50
        .arm
func_ov004_021f4e50:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x20
    mov r1, #0x4
    bl func_ov004_021ff71c
    ldr r1, _LIT0
    mov r2, #0x0
    str r0, [r1]
    strb r2, [r0, #0x1d]
    bl func_ov004_021f4d38
    mov r0, #0x1
    bl func_ov004_021e3c54
    mov r0, #0x2f
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3620
    mov r0, #0x0
    bl func_ov004_021e38ac
    bl func_ov004_021f4c1c
    bl func_ov004_021f4598
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293994
_LIT1: .word func_ov004_021f4bc0
