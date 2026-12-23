; func_ov004_021fb738 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_02093bfc
        .extern func_020a3afc
        .extern func_ov004_021fae20
        .extern func_ov004_021fb664
        .global func_ov004_021fb738
        .arm
func_ov004_021fb738:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r5, r0
    mov r4, r1
    mov r0, #0x2
    bl func_ov004_021fae20
    mov r0, r4
    bl func_020a3afc
    cmp r0, #0x0
    beq .L_38
    mov r0, #0x7
    bl func_ov004_021fae20
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_38:
    mov r0, r5
    bl func_ov004_021fb664
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, pc}
    bl func_02093bfc
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
