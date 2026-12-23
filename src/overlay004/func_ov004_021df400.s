; func_ov004_021df400 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02292594
        .extern func_020a73d4
        .global func_ov004_021df400
        .thumb
func_ov004_021df400:
    push {r4, r5, lr}
    sub sp, #0x4
    add r4, r0, #0x0
    mul r4, r1
    add r0, r4, #0x0
    ldr r1, _LIT0
    ldr r1, [r1]
    blx r1
    add r5, r0, #0x0
    cmp r5, #0x0
    beq .L_1e
    mov r1, #0x0
    add r2, r4, #0x0
    bl func_020a73d4
.L_1e:
    add r0, r5, #0x0
    add sp, #0x4
    pop {r4, r5}
    pop {r3}
    bx r3
_LIT0: .word data_ov004_02292594
