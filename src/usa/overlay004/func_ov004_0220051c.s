; func_ov004_0220051c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_0209a838
        .extern func_0209a8c4
        .global func_ov004_0220051c
        .arm
func_ov004_0220051c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    add r0, sp, #0x0
    bl func_0209a838
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, [sp]
    cmp r0, #0xf
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    mov r0, #0xf
    bl func_0209a8c4
    add sp, sp, #0x4
    ldmia sp!, {pc}
