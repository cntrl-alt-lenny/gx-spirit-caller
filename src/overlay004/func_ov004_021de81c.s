; func_ov004_021de81c - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern func_0209448c
        .extern func_02094688
        .global func_ov004_021de81c
        .thumb
func_ov004_021de81c:
    push {r4, r5, lr}
    sub sp, #0x4
    add r5, r0, #0x0
    add r4, r1, #0x0
    mov r1, #0x0
    add r0, sp, #0x0
    strh r1, [r0]
    ldrh r0, [r0]
    add r1, r4, #0x0
    add r1, #0xc
    mov r2, #0x20
    bl func_0209448c
    ldr r0, [r5]
    strh r0, [r4, #0xa]
    add r0, r5, #0x4
    add r1, r4, #0x0
    add r1, #0xc
    ldrh r2, [r4, #0xa]
    bl func_02094688
    add sp, #0x4
    pop {r4, r5}
    pop {r3}
    bx r3
