; func_ov004_021fb4d8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_02093b08
        .extern func_020a3a08
        .extern func_ov004_021fabc0
        .extern func_ov004_021fb404
        .global func_ov004_021fb4d8
        .arm
func_ov004_021fb4d8:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r5, r0
    mov r4, r1
    mov r0, #0x2
    bl func_ov004_021fabc0
    mov r0, r4
    bl func_020a3a08
    cmp r0, #0x0
    beq .L_38
    mov r0, #0x7
    bl func_ov004_021fabc0
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_38:
    mov r0, r5
    bl func_ov004_021fb404
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, pc}
    bl func_02093b08
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
