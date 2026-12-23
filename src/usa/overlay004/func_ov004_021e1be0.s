; func_ov004_021e1be0 - byte-exact Thumb disassembly of USA overlay 4.

        .text
        .extern func_0206ec58
        .global func_ov004_021e1be0
        .thumb
func_ov004_021e1be0:
    push {lr}
    sub sp, #0x4
    str r1, [sp]
    add r1, r3, #0x0
    ldr r2, [sp, #0x8]
    mov r3, #0x0
    bl func_0206ec58
    cmp r0, #0x0
    bge .L_18
    mov r0, #0x3
    mvn r0, r0
.L_18:
    add sp, #0x4
    pop {r3}
    bx r3
