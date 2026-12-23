; func_ov004_02200740 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .global func_ov004_02200740
        .arm
func_ov004_02200740:
    cmp r1, #0x0
    mov r3, #0x0
    ble .L_24
.L_c:
    ldrb r2, [r0, r3]
    cmp r2, #0x0
    beq .L_24
    add r3, r3, #0x1
    cmp r3, r1
    blt .L_c
.L_24:
    mov r0, r3
    bx lr
