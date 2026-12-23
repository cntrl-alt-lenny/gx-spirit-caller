; func_ov004_021fc15c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_0209e828
        .extern func_ov004_021fb844
        .extern func_ov004_021fc12c
        .extern func_ov004_021fc9b0
        .extern func_ov004_021fc9d0
        .global func_ov004_021fc15c
        .arm
func_ov004_021fc15c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x3
    bl func_ov004_021fc9d0
    ldr r0, _LIT0
    mov r1, #0x0
    bl func_0209e828
    cmp r0, #0x2
    addeq sp, sp, #0x4
    moveq r0, #0x1
    ldmeqia sp!, {pc}
    bl func_ov004_021fc9b0
    bl func_ov004_021fb844
    mov r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021fc12c
