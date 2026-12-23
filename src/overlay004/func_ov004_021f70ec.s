; func_ov004_021f70ec - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c20
        .extern func_020944a4
        .extern func_ov004_02200aac
        .global func_ov004_021f70ec
        .arm
func_ov004_021f70ec:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    mov r1, #0x5000000
    mov r2, #0x200
    bl func_020944a4
    mov r1, r4
    mov r0, #0x1
    bl func_ov004_02200aac
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293c20
