; func_ov004_021f0930 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293970
        .extern func_0208bcf8
        .global func_ov004_021f0930
        .arm
func_ov004_021f0930:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, r0
    ldrh r0, [r1]
    mov r1, #0x1d
    bl func_0208bcf8
    mov r1, #0x0
.L_1c:
    cmp r0, r4
    moveq r0, r1
    ldmeqia sp!, {r4, pc}
    add r1, r1, #0x1
    cmp r1, #0x4
    add r0, r0, #0x1
    blt .L_1c
    mvn r0, #0x0
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293970
