; func_ov004_021e3bd4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938b4
        .extern func_0208fb10
        .extern func_0209281c
        .extern func_ov004_0220084c
        .global func_ov004_021e3bd4
        .arm
func_ov004_021e3bd4:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    mov r1, #0xc0
    bl func_0209281c
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    mov r2, #0xc0
    bl func_0208fb10
    mov r1, r4
    mov r0, #0x1
    bl func_ov004_0220084c
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022938b4
