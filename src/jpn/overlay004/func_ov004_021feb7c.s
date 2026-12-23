; func_ov004_021feb7c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_02080198
        .extern func_ov004_021fdf50
        .extern func_ov004_021fe0d0
        .extern func_ov004_021fe158
        .extern func_ov004_021fe218
        .global func_ov004_021feb7c
        .arm
func_ov004_021feb7c:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x10
    mov r6, r3
    mov r4, r0
    mov r8, r1
    mov r0, r6
    mov r1, #0x0
    mov r7, r2
    bl func_ov004_021fe218
    mov r2, #0x0
    mov r5, r0
    mov r0, r6
    mvn r1, #0x0
    mov r3, r2
    bl func_ov004_021fe158
    mov r0, r6
    mvn r1, #0x0
    mov r2, #0x0
    mov r3, #0xf
    bl func_ov004_021fe0d0
    mov r0, r6
    mvn r1, #0x0
    ldr r2, [sp, #0x28]
    bl func_ov004_021fdf50
    str r7, [sp]
    mov r0, r5
    mov r3, r8
    mov r1, #0x0
    str r1, [sp, #0x4]
    ldrh r2, [r4, #0x34]
    mov r1, #0x2
    str r2, [sp, #0x8]
    str r1, [sp, #0xc]
    ldrb r1, [r4, #0x36]
    ldrb r2, [r4, #0x37]
    bl func_02080198
    add sp, sp, #0x10
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
