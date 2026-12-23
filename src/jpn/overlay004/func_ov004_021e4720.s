; func_ov004_021e4720 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02208ec8
        .extern data_ov004_02208eca
        .extern data_ov004_022938bc
        .extern func_ov004_021fdf50
        .extern func_ov004_021fdfc4
        .extern func_ov004_021fe218
        .extern func_ov004_021fe5c8
        .global func_ov004_021e4720
        .arm
func_ov004_021e4720:
    stmdb sp!, {r4, lr}
    ldr r0, _LIT0
    ldr r1, [r0]
    add r0, r1, #0x100
    ldrsb r0, [r0, #0x21]
    sub r0, r0, #0x2f
    cmp r0, #0x5
    addls pc, pc, r0, lsl #0x2
    b .L_64
    b .L_3c
    b .L_44
    b .L_4c
    b .L_54
    b .L_5c
    b .L_5c
.L_3c:
    mov r4, #0x42
    b .L_68
.L_44:
    mov r4, #0x41
    b .L_68
.L_4c:
    mov r4, #0x43
    b .L_68
.L_54:
    mov r4, #0x41
    b .L_68
.L_5c:
    mov r4, #0x45
    b .L_68
.L_64:
    mov r4, #0x40
.L_68:
    ldr r0, [r1, #0x114]
    mov r1, #0x0
    bl func_ov004_021fe218
    mov r2, r0
    mov r1, r4
    mov r0, #0x0
    bl func_ov004_021fe5c8
    ldr r0, _LIT0
    mvn r1, #0x0
    ldr r0, [r0]
    mov r2, #0x2
    ldr r0, [r0, #0x114]
    bl func_ov004_021fdf50
    ldr r0, _LIT0
    ldr r2, _LIT1
    ldr r3, [r0]
    mvn r1, #0x0
    add r0, r3, #0x100
    ldrsb ip, [r0, #0x21]
    ldr r0, [r3, #0x114]
    ldr r3, _LIT2
    mov ip, ip, lsl #0x2
    ldrh r2, [r2, ip]
    ldrh r3, [r3, ip]
    bl func_ov004_021fdfc4
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022938bc
_LIT1: .word data_ov004_02208ec8
_LIT2: .word data_ov004_02208eca
