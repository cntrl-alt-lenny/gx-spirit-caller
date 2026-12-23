; func_ov004_021e1b9c - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern func_0206e100
        .extern func_0206e5fc
        .extern func_ov004_021e1be0
        .global func_ov004_021e1b9c
        .thumb
func_ov004_021e1b9c:
    push {r4, r5, r6, lr}
    sub sp, #0x10
    add r5, r0, #0x0
    add r6, r1, #0x0
    add r4, r2, #0x0
    mov r0, #0x8
    add r1, sp, #0x4
    strb r0, [r1]
    mov r0, #0x2
    strb r0, [r1, #0x1]
    mov r0, #0x0
    mvn r0, r0
    str r0, [sp, #0x8]
    ldr r0, _LIT0
    strh r0, [r1, #0x2]
    bl func_0206e100
    add r1, sp, #0xc
    bl func_0206e5fc
    str r4, [sp]
    add r0, r5, #0x0
    add r1, sp, #0x4
    add r2, sp, #0xc
    add r3, r6, #0x0
    bl func_ov004_021e1be0
    add sp, #0x10
    pop {r4, r5, r6}
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word 0x000001e6
