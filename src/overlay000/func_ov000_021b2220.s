; func_ov000_021b2220 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c9c18
        .extern func_ov000_021ac85c
        .extern func_ov000_021acaac
        .extern func_ov000_021acdc0
        .global func_ov000_021b2220
        .arm
func_ov000_021b2220:
    stmdb sp!, {r3, r4, r5, r6, r7, r8, r9, lr}
    ldr r7, _LIT0
    mov r1, #0x0
    mov r2, r7
.L_10:
    ldr r0, [r2, #0x70]
    cmp r0, #0x0
    movne r0, #0x0
    ldmneia sp!, {r3, r4, r5, r6, r7, r8, r9, pc}
    add r1, r1, #0x1
    cmp r1, #0x2
    add r2, r2, #0xa0
    blt .L_10
    mov r9, #0x0
    mov r8, #0x80
    mov r5, #0x100
    mvn r6, #0xff
    mov r4, r9
.L_44:
    ldr r0, [r7, #0x68]
    cmp r0, #0x0
    beq .L_58
    mov r0, r7
    bl func_ov000_021acaac
.L_58:
    mov r0, r7
    bl func_ov000_021ac85c
    add r0, r9, #0x1
    str r8, [r7, #0x78]
    mov r0, r0, lsl #0x9
    str r0, [r7, #0x7c]
    ldr r0, [r7, #0x98]
    cmp r9, #0x0
    orr r2, r0, #0x1000000
    bic r0, r2, #0x1f000
    orr r1, r0, #0x9000
    bic r0, r1, #0x60000
    movne r1, r6
    orr r0, r0, #0x40000
    moveq r1, r5
    str r0, [r7, #0x98]
    mov r0, r7
    mov r2, r4
    mov r1, r1, lsl #0xc
    bl func_ov000_021acdc0
    ldr r0, [r7, #0x98]
    add r9, r9, #0x1
    orr r0, r0, #0x20000000
    str r0, [r7, #0x98]
    cmp r9, #0x2
    add r7, r7, #0xa0
    add r8, r8, #0xe000
    blt .L_44
    mov r0, #0x1
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, pc}
_LIT0: .word data_ov000_021c9c18
