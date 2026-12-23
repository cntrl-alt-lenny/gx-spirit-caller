; func_ov004_021df2fc - byte-exact Thumb disassembly of USA overlay 4.

        .text
        .extern func_ov004_021df268
        .extern func_ov004_021df29c
        .global func_ov004_021df2fc
        .thumb
func_ov004_021df2fc:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x84
    add r5, r0, #0x0
    ldr r0, [r5]
    str r0, [sp]
    ldr r4, [r5, #0x4]
    ldr r6, [r5, #0x8]
    ldr r7, [r5, #0xc]
    add r0, sp, #0x40
    mov r2, #0x40
    bl func_ov004_021df29c
    ldr r0, [sp, #0x40]
    str r0, [sp, #0x4]
    add r1, r4, #0x0
    and r1, r6
    mvn r0, r4
    and r0, r7
    orr r1, r0
    ldr r0, [sp, #0x4]
    add r1, r0, r1
    ldr r0, _LIT0
    sub r1, r1, r0
    ldr r0, [sp]
    add r0, r0, r1
    lsl r1, r0, #0x7
    lsr r0, r0, #0x19
    orr r1, r0
    add r0, r1, r4
    ldr r1, [sp, #0x44]
    str r1, [sp, #0x8]
    add r1, r0, #0x0
    and r1, r4
    mvn r2, r0
    and r2, r6
    orr r1, r2
    ldr r2, [sp, #0x8]
    add r2, r2, r1
    ldr r1, _LIT1
    sub r1, r2, r1
    add r1, r7, r1
    lsl r2, r1, #0xc
    lsr r1, r1, #0x14
    orr r2, r1
    add r3, r2, r0
    ldr r1, [sp, #0x48]
    str r1, [sp, #0xc]
    add r1, r3, #0x0
    and r1, r0
    mvn r2, r3
    and r2, r4
    orr r1, r2
    ldr r2, [sp, #0xc]
    add r2, r2, r1
    ldr r1, _LIT2
    add r1, r2, r1
    add r1, r6, r1
    lsl r2, r1, #0x11
    lsr r1, r1, #0xf
    orr r2, r1
    add r2, r2, r3
    ldr r1, [sp, #0x4c]
    str r1, [sp, #0x10]
    add r1, r2, #0x0
    and r1, r3
    mvn r6, r2
    and r6, r0
    orr r1, r6
    ldr r6, [sp, #0x10]
    add r6, r6, r1
    ldr r1, _LIT3
    sub r1, r6, r1
    add r1, r4, r1
    lsl r4, r1, #0x16
    lsr r1, r1, #0xa
    orr r4, r1
    add r1, r4, r2
    ldr r4, [sp, #0x50]
    str r4, [sp, #0x14]
    add r4, r1, #0x0
    and r4, r2
    mvn r6, r1
    and r6, r3
    orr r4, r6
    ldr r6, [sp, #0x14]
    add r6, r6, r4
    ldr r4, _LIT4
    sub r4, r6, r4
    add r0, r0, r4
    lsl r4, r0, #0x7
    lsr r0, r0, #0x19
    orr r4, r0
    add r4, r4, r1
    ldr r0, [sp, #0x54]
    str r0, [sp, #0x18]
    add r0, r4, #0x0
    and r0, r1
    mvn r6, r4
    and r6, r2
    orr r0, r6
    ldr r6, [sp, #0x18]
    add r6, r6, r0
    ldr r0, _LIT5
    add r0, r6, r0
    add r0, r3, r0
    lsl r3, r0, #0xc
    lsr r0, r0, #0x14
    orr r3, r0
    add r3, r3, r4
    ldr r0, [sp, #0x58]
    str r0, [sp, #0x1c]
    add r0, r3, #0x0
    and r0, r4
    mvn r6, r3
    and r6, r1
    orr r0, r6
    ldr r6, [sp, #0x1c]
    add r6, r6, r0
    ldr r0, _LIT6
    sub r0, r6, r0
    add r0, r2, r0
    lsl r2, r0, #0x11
    lsr r0, r0, #0xf
    orr r2, r0
    add r0, r2, r3
    ldr r2, [sp, #0x5c]
    str r2, [sp, #0x20]
    add r2, r0, #0x0
    and r2, r3
    mvn r6, r0
    and r6, r4
    orr r2, r6
    ldr r6, [sp, #0x20]
    add r6, r6, r2
    ldr r2, _LIT7
    sub r2, r6, r2
    add r1, r1, r2
    lsl r2, r1, #0x16
    lsr r1, r1, #0xa
    orr r2, r1
    add r6, r2, r0
    ldr r1, [sp, #0x60]
    str r1, [sp, #0x24]
    add r1, r6, #0x0
    and r1, r0
    mvn r2, r6
    and r2, r3
    orr r1, r2
    ldr r2, [sp, #0x24]
    add r2, r2, r1
    ldr r1, _LIT8
    add r1, r2, r1
    add r1, r4, r1
    lsl r2, r1, #0x7
    lsr r1, r1, #0x19
    orr r2, r1
    add r2, r2, r6
    ldr r1, [sp, #0x64]
    str r1, [sp, #0x28]
    add r1, r2, #0x0
    and r1, r6
    mvn r4, r2
    and r4, r0
    orr r1, r4
    ldr r4, [sp, #0x28]
    add r4, r4, r1
    ldr r1, _LIT9
    sub r1, r4, r1
    add r1, r3, r1
    lsl r3, r1, #0xc
    lsr r1, r1, #0x14
    orr r3, r1
    add r1, r3, r2
    ldr r3, [sp, #0x68]
    str r3, [sp, #0x2c]
    add r3, r1, #0x0
    and r3, r2
    mvn r4, r1
    and r4, r6
    orr r3, r4
    ldr r4, [sp, #0x2c]
    add r4, r4, r3
    ldr r3, _LIT10
    sub r3, r4, r3
    add r0, r0, r3
    lsl r3, r0, #0x11
    lsr r0, r0, #0xf
    orr r3, r0
    add r4, r3, r1
    ldr r0, [sp, #0x6c]
    str r0, [sp, #0x30]
    add r0, r4, #0x0
    and r0, r1
    mvn r3, r4
    and r3, r2
    orr r0, r3
    ldr r3, [sp, #0x30]
    add r3, r3, r0
    ldr r0, _LIT11
    sub r0, r3, r0
    add r0, r6, r0
    lsl r3, r0, #0x16
    lsr r0, r0, #0xa
    orr r3, r0
    add r3, r3, r4
    ldr r0, [sp, #0x70]
    str r0, [sp, #0x34]
    add r0, r3, #0x0
    and r0, r4
    mvn r6, r3
    and r6, r1
    orr r0, r6
    ldr r6, [sp, #0x34]
    add r6, r6, r0
    ldr r0, _LIT12
    add r0, r6, r0
    add r0, r2, r0
    lsl r2, r0, #0x7
    lsr r0, r0, #0x19
    orr r2, r0
    add r0, r2, r3
    ldr r2, [sp, #0x74]
    str r2, [sp, #0x38]
    add r2, r0, #0x0
    and r2, r3
    mvn r6, r0
    and r6, r4
    orr r2, r6
    ldr r6, [sp, #0x38]
    add r6, r6, r2
    ldr r2, _LIT13
    sub r2, r6, r2
    add r1, r1, r2
    lsl r2, r1, #0xc
    lsr r1, r1, #0x14
    orr r2, r1
    add r6, r2, r0
    mvn r2, r6
    ldr r7, [sp, #0x78]
    add r1, r6, #0x0
    and r1, r0
    and r2, r3
    orr r1, r2
    add r2, r7, r1
    ldr r1, _LIT14
    sub r1, r2, r1
    add r1, r4, r1
    lsl r2, r1, #0x11
    lsr r1, r1, #0xf
    orr r2, r1
    add r2, r2, r6
    mvn r4, r2
    ldr r1, [sp, #0x7c]
    str r1, [sp, #0x3c]
    add r1, r2, #0x0
    and r1, r6
    and r4, r0
    orr r1, r4
    ldr r4, [sp, #0x3c]
    add r4, r4, r1
    ldr r1, _LIT15
    add r1, r4, r1
    add r1, r3, r1
    lsl r3, r1, #0x16
    lsr r1, r1, #0xa
    orr r3, r1
    add r1, r3, r2
    add r3, r1, #0x0
    and r3, r6
    add r4, r2, #0x0
    bic r4, r6
    orr r3, r4
    ldr r4, [sp, #0x8]
    add r4, r4, r3
    ldr r3, _LIT16
    sub r3, r4, r3
    add r0, r0, r3
    lsl r3, r0, #0x5
    lsr r0, r0, #0x1b
    orr r3, r0
    add r4, r3, r1
    add r0, r4, #0x0
    and r0, r2
    add r3, r1, #0x0
    bic r3, r2
    orr r0, r3
    ldr r3, [sp, #0x1c]
    add r3, r3, r0
    ldr r0, _LIT17
    sub r0, r3, r0
    add r0, r6, r0
    lsl r3, r0, #0x9
    lsr r0, r0, #0x17
    orr r3, r0
    add r3, r3, r4
    add r0, r3, #0x0
    and r0, r1
    add r6, r4, #0x0
    bic r6, r1
    orr r0, r6
    ldr r6, [sp, #0x30]
    add r6, r6, r0
    ldr r0, _LIT18
    add r0, r6, r0
    add r0, r2, r0
    lsl r2, r0, #0xe
    lsr r0, r0, #0x12
    orr r2, r0
    add r0, r2, r3
    add r2, r0, #0x0
    and r2, r4
    add r6, r3, #0x0
    bic r6, r4
    orr r2, r6
    ldr r6, [sp, #0x4]
    add r6, r6, r2
    ldr r2, _LIT19
    sub r2, r6, r2
    add r1, r1, r2
    lsl r2, r1, #0x14
    lsr r1, r1, #0xc
    orr r2, r1
    add r6, r2, r0
    add r1, r6, #0x0
    and r1, r3
    add r2, r0, #0x0
    bic r2, r3
    orr r1, r2
    ldr r2, [sp, #0x18]
    add r2, r2, r1
    ldr r1, _LIT20
    sub r1, r2, r1
    add r1, r4, r1
    lsl r2, r1, #0x5
    lsr r1, r1, #0x1b
    orr r2, r1
    add r2, r2, r6
    add r1, r2, #0x0
    and r1, r0
    add r4, r6, #0x0
    bic r4, r0
    orr r1, r4
    ldr r4, [sp, #0x2c]
    add r4, r4, r1
    ldr r1, _LIT21
    add r1, r4, r1
    add r1, r3, r1
    lsl r3, r1, #0x9
    lsr r1, r1, #0x17
    orr r3, r1
    add r1, r3, r2
    add r3, r1, #0x0
    and r3, r6
    add r4, r2, #0x0
    bic r4, r6
    orr r3, r4
    ldr r4, [sp, #0x3c]
    add r4, r4, r3
    ldr r3, _LIT22
    sub r3, r4, r3
    add r0, r0, r3
    lsl r3, r0, #0xe
    lsr r0, r0, #0x12
    orr r3, r0
    add r4, r3, r1
    add r0, r4, #0x0
    and r0, r2
    add r3, r1, #0x0
    bic r3, r2
    orr r0, r3
    ldr r3, [sp, #0x14]
    add r3, r3, r0
    ldr r0, _LIT23
    sub r0, r3, r0
    add r0, r6, r0
    lsl r3, r0, #0x14
    lsr r0, r0, #0xc
    orr r3, r0
    add r3, r3, r4
    add r0, r3, #0x0
    and r0, r1
    add r6, r4, #0x0
    bic r6, r1
    orr r0, r6
    ldr r6, [sp, #0x28]
    add r6, r6, r0
    ldr r0, _LIT24
    add r0, r6, r0
    add r0, r2, r0
    lsl r2, r0, #0x5
    lsr r0, r0, #0x1b
    orr r2, r0
    add r0, r2, r3
    add r6, r0, #0x0
    and r6, r4
    add r2, r3, #0x0
    bic r2, r4
    orr r6, r2
    add r6, r7, r6
    ldr r2, _LIT25
    sub r2, r6, r2
    add r1, r1, r2
    lsl r2, r1, #0x9
    lsr r1, r1, #0x17
    orr r2, r1
    add r6, r2, r0
    add r1, r6, #0x0
    and r1, r3
    add r2, r0, #0x0
    bic r2, r3
    orr r1, r2
    ldr r2, [sp, #0x10]
    add r2, r2, r1
    ldr r1, _LIT26
    sub r1, r2, r1
    add r1, r4, r1
    lsl r2, r1, #0xe
    lsr r1, r1, #0x12
    orr r2, r1
    add r2, r2, r6
    add r1, r2, #0x0
    and r1, r0
    add r4, r6, #0x0
    bic r4, r0
    orr r1, r4
    ldr r4, [sp, #0x24]
    add r4, r4, r1
    ldr r1, _LIT27
    add r1, r4, r1
    add r1, r3, r1
    lsl r3, r1, #0x14
    lsr r1, r1, #0xc
    orr r3, r1
    add r1, r3, r2
    add r3, r1, #0x0
    and r3, r6
    add r4, r2, #0x0
    bic r4, r6
    orr r3, r4
    ldr r4, [sp, #0x38]
    add r4, r4, r3
    ldr r3, _LIT28
    sub r3, r4, r3
    add r0, r0, r3
    lsl r3, r0, #0x5
    lsr r0, r0, #0x1b
    orr r3, r0
    add r4, r3, r1
    add r0, r4, #0x0
    and r0, r2
    add r3, r1, #0x0
    bic r3, r2
    orr r0, r3
    ldr r3, [sp, #0xc]
    add r3, r3, r0
    ldr r0, _LIT29
    sub r0, r3, r0
    add r0, r6, r0
    lsl r3, r0, #0x9
    lsr r0, r0, #0x17
    orr r3, r0
    add r3, r3, r4
    add r0, r3, #0x0
    and r0, r1
    add r6, r4, #0x0
    bic r6, r1
    orr r0, r6
    ldr r6, [sp, #0x20]
    add r6, r6, r0
    ldr r0, _LIT30
    add r0, r6, r0
    add r0, r2, r0
    lsl r2, r0, #0xe
    lsr r0, r0, #0x12
    orr r2, r0
    add r0, r2, r3
    add r2, r0, #0x0
    and r2, r4
    add r6, r3, #0x0
    bic r6, r4
    orr r2, r6
    ldr r6, [sp, #0x34]
    add r6, r6, r2
    ldr r2, _LIT31
    sub r2, r6, r2
    add r1, r1, r2
    lsl r2, r1, #0x14
    lsr r1, r1, #0xc
    orr r2, r1
    add r6, r2, r0
    add r2, r6, #0x0
    eor r2, r0
    add r1, r3, #0x0
    eor r1, r2
    ldr r2, [sp, #0x18]
    add r2, r2, r1
    ldr r1, _LIT32
    sub r1, r2, r1
    add r1, r4, r1
    lsl r2, r1, #0x4
    lsr r1, r1, #0x1c
    orr r2, r1
    add r2, r2, r6
    add r4, r2, #0x0
    eor r4, r6
    add r1, r0, #0x0
    eor r1, r4
    ldr r4, [sp, #0x24]
    add r4, r4, r1
    ldr r1, _LIT33
    sub r1, r4, r1
    add r1, r3, r1
    lsl r3, r1, #0xb
    lsr r1, r1, #0x15
    orr r3, r1
    add r1, r3, r2
    add r4, r1, #0x0
    eor r4, r2
    add r3, r6, #0x0
    eor r3, r4
    ldr r4, [sp, #0x30]
    add r4, r4, r3
    ldr r3, _LIT34
    b .L_4a4
_LIT0: .word 0x28955b88
_LIT1: .word 0x173848aa
_LIT2: .word 0x242070db
_LIT3: .word 0x3e423112
_LIT4: .word 0x0a83f051
_LIT5: .word 0x4787c62a
_LIT6: .word 0x57cfb9ed
_LIT7: .word 0x02b96aff
_LIT8: .word 0x698098d8
_LIT9: .word 0x74bb0851
_LIT10: .word 0x0000a44f
_LIT11: .word 0x76a32842
_LIT12: .word 0x6b901122
_LIT13: .word 0x02678e6d
_LIT14: .word 0x5986bc72
_LIT15: .word 0x49b40821
_LIT16: .word 0x09e1da9e
_LIT17: .word 0x3fbf4cc0
_LIT18: .word 0x265e5a51
_LIT19: .word 0x16493856
_LIT20: .word 0x29d0efa3
_LIT21: .word 0x02441453
_LIT22: .word 0x275e197f
_LIT23: .word 0x182c0438
_LIT24: .word 0x21e1cde6
_LIT25: .word 0x3cc8f82a
_LIT26: .word 0x0b2af279
_LIT27: .word 0x455a14ed
_LIT28: .word 0x561c16fb
_LIT29: .word 0x03105c08
_LIT30: .word 0x676f02d9
_LIT31: .word 0x72d5b376
_LIT32: .word 0x0005c6be
_LIT33: .word 0x788e097f
_LIT34: .word 0x6d9d6122
.L_4a4:
    add r3, r4, r3
    add r0, r0, r3
    lsl r3, r0, #0x10
    lsr r0, r0, #0x10
    orr r3, r0
    add r4, r3, r1
    add r0, r4, #0x0
    eor r0, r1
    add r3, r2, #0x0
    eor r3, r0
    add r3, r7, r3
    ldr r0, _LIT35
    sub r0, r3, r0
    add r0, r6, r0
    lsl r3, r0, #0x17
    lsr r0, r0, #0x9
    orr r3, r0
    add r3, r3, r4
    add r6, r3, #0x0
    eor r6, r4
    add r0, r1, #0x0
    eor r0, r6
    ldr r6, [sp, #0x8]
    add r6, r6, r0
    ldr r0, _LIT36
    sub r0, r6, r0
    add r0, r2, r0
    lsl r2, r0, #0x4
    lsr r0, r0, #0x1c
    orr r2, r0
    add r0, r2, r3
    add r6, r0, #0x0
    eor r6, r3
    add r2, r4, #0x0
    eor r2, r6
    ldr r6, [sp, #0x14]
    add r6, r6, r2
    ldr r2, _LIT37
    add r2, r6, r2
    add r1, r1, r2
    lsl r2, r1, #0xb
    lsr r1, r1, #0x15
    orr r2, r1
    add r6, r2, r0
    add r2, r6, #0x0
    eor r2, r0
    add r1, r3, #0x0
    eor r1, r2
    ldr r2, [sp, #0x20]
    add r2, r2, r1
    ldr r1, _LIT38
    sub r1, r2, r1
    add r1, r4, r1
    lsl r2, r1, #0x10
    lsr r1, r1, #0x10
    orr r2, r1
    add r2, r2, r6
    add r4, r2, #0x0
    eor r4, r6
    add r1, r0, #0x0
    eor r1, r4
    ldr r4, [sp, #0x2c]
    add r4, r4, r1
    ldr r1, _LIT39
    sub r1, r4, r1
    add r1, r3, r1
    lsl r3, r1, #0x17
    lsr r1, r1, #0x9
    orr r3, r1
    add r1, r3, r2
    add r4, r1, #0x0
    eor r4, r2
    add r3, r6, #0x0
    eor r3, r4
    ldr r4, [sp, #0x38]
    add r4, r4, r3
    ldr r3, _LIT40
    add r3, r4, r3
    add r0, r0, r3
    lsl r3, r0, #0x4
    lsr r0, r0, #0x1c
    orr r3, r0
    add r4, r3, r1
    add r3, r4, #0x0
    eor r3, r1
    add r0, r2, #0x0
    eor r0, r3
    ldr r3, [sp, #0x4]
    add r3, r3, r0
    ldr r0, _LIT41
    sub r0, r3, r0
    add r0, r6, r0
    lsl r3, r0, #0xb
    lsr r0, r0, #0x15
    orr r3, r0
    add r3, r3, r4
    add r6, r3, #0x0
    eor r6, r4
    add r0, r1, #0x0
    eor r0, r6
    ldr r6, [sp, #0x10]
    add r6, r6, r0
    ldr r0, _LIT42
    sub r0, r6, r0
    add r0, r2, r0
    lsl r2, r0, #0x10
    lsr r0, r0, #0x10
    orr r2, r0
    add r0, r2, r3
    add r6, r0, #0x0
    eor r6, r3
    add r2, r4, #0x0
    eor r2, r6
    ldr r6, [sp, #0x1c]
    add r6, r6, r2
    ldr r2, _LIT43
    add r2, r6, r2
    add r1, r1, r2
    lsl r2, r1, #0x17
    lsr r1, r1, #0x9
    orr r2, r1
    add r6, r2, r0
    add r2, r6, #0x0
    eor r2, r0
    add r1, r3, #0x0
    eor r1, r2
    ldr r2, [sp, #0x28]
    add r2, r2, r1
    ldr r1, _LIT44
    sub r1, r2, r1
    add r1, r4, r1
    lsl r2, r1, #0x4
    lsr r1, r1, #0x1c
    orr r2, r1
    add r2, r2, r6
    add r4, r2, #0x0
    eor r4, r6
    add r1, r0, #0x0
    eor r1, r4
    ldr r4, [sp, #0x34]
    add r4, r4, r1
    ldr r1, _LIT45
    sub r1, r4, r1
    add r1, r3, r1
    lsl r3, r1, #0xb
    lsr r1, r1, #0x15
    orr r3, r1
    add r1, r3, r2
    add r4, r1, #0x0
    eor r4, r2
    add r3, r6, #0x0
    eor r3, r4
    ldr r4, [sp, #0x3c]
    add r4, r4, r3
    ldr r3, _LIT46
    add r3, r4, r3
    add r0, r0, r3
    lsl r3, r0, #0x10
    lsr r0, r0, #0x10
    orr r3, r0
    add r4, r3, r1
    add r3, r4, #0x0
    eor r3, r1
    add r0, r2, #0x0
    eor r0, r3
    ldr r3, [sp, #0xc]
    add r3, r3, r0
    ldr r0, _LIT47
    sub r0, r3, r0
    add r0, r6, r0
    lsl r3, r0, #0x17
    lsr r0, r0, #0x9
    orr r3, r0
    add r3, r3, r4
    mvn r6, r1
    add r0, r3, #0x0
    orr r0, r6
    add r6, r4, #0x0
    eor r6, r0
    ldr r0, [sp, #0x4]
    add r6, r0, r6
    ldr r0, _LIT48
    sub r0, r6, r0
    add r0, r2, r0
    lsl r2, r0, #0x6
    lsr r0, r0, #0x1a
    orr r2, r0
    add r0, r2, r3
    mvn r6, r4
    add r2, r0, #0x0
    orr r2, r6
    add r6, r3, #0x0
    eor r6, r2
    ldr r2, [sp, #0x20]
    add r6, r2, r6
    ldr r2, _LIT49
    add r2, r6, r2
    add r1, r1, r2
    lsl r2, r1, #0xa
    lsr r1, r1, #0x16
    orr r2, r1
    add r1, r2, r0
    mvn r2, r3
    add r6, r1, #0x0
    orr r6, r2
    add r2, r0, #0x0
    eor r2, r6
    add r6, r7, r2
    ldr r2, _LIT50
    sub r2, r6, r2
    add r2, r4, r2
    lsl r4, r2, #0xf
    lsr r2, r2, #0x11
    orr r4, r2
    add r2, r4, r1
    mvn r6, r0
    add r4, r2, #0x0
    orr r4, r6
    add r6, r1, #0x0
    eor r6, r4
    ldr r4, [sp, #0x18]
    add r6, r4, r6
    ldr r4, _LIT51
    sub r4, r6, r4
    add r3, r3, r4
    lsl r4, r3, #0x15
    lsr r3, r3, #0xb
    orr r4, r3
    add r4, r4, r2
    mvn r6, r1
    add r3, r4, #0x0
    orr r3, r6
    add r6, r2, #0x0
    eor r6, r3
    ldr r3, [sp, #0x34]
    add r6, r3, r6
    ldr r3, _LIT52
    add r3, r6, r3
    add r0, r0, r3
    lsl r3, r0, #0x6
    lsr r0, r0, #0x1a
    orr r3, r0
    add r3, r3, r4
    mvn r6, r2
    add r0, r3, #0x0
    orr r0, r6
    add r6, r4, #0x0
    eor r6, r0
    ldr r0, [sp, #0x10]
    add r6, r0, r6
    ldr r0, _LIT53
    sub r0, r6, r0
    add r0, r1, r0
    lsl r1, r0, #0xa
    lsr r0, r0, #0x16
    orr r1, r0
    add r0, r1, r3
    mvn r6, r4
    add r1, r0, #0x0
    orr r1, r6
    add r6, r3, #0x0
    eor r6, r1
    ldr r1, [sp, #0x2c]
    add r6, r1, r6
    ldr r1, _LIT54
    sub r1, r6, r1
    add r1, r2, r1
    lsl r2, r1, #0xf
    lsr r1, r1, #0x11
    orr r2, r1
    add r6, r2, r0
    mvn r2, r3
    add r1, r6, #0x0
    orr r1, r2
    add r2, r0, #0x0
    eor r2, r1
    ldr r1, [sp, #0x8]
    add r2, r1, r2
    ldr r1, _LIT55
    sub r1, r2, r1
    add r1, r4, r1
    lsl r2, r1, #0x15
    lsr r1, r1, #0xb
    orr r2, r1
    add r2, r2, r6
    mvn r4, r0
    add r1, r2, #0x0
    orr r1, r4
    add r4, r6, #0x0
    eor r4, r1
    ldr r1, [sp, #0x24]
    add r4, r1, r4
    ldr r1, _LIT56
    add r1, r4, r1
    add r1, r3, r1
    lsl r3, r1, #0x6
    lsr r1, r1, #0x1a
    orr r3, r1
    add r1, r3, r2
    mvn r4, r6
    add r3, r1, #0x0
    orr r3, r4
    add r4, r2, #0x0
    eor r4, r3
    ldr r3, [sp, #0x3c]
    add r4, r3, r4
    ldr r3, _LIT57
    sub r3, r4, r3
    add r0, r0, r3
    lsl r3, r0, #0xa
    lsr r0, r0, #0x16
    orr r3, r0
    add r4, r3, r1
    mvn r3, r2
    add r0, r4, #0x0
    orr r0, r3
    add r3, r1, #0x0
    eor r3, r0
    ldr r0, [sp, #0x1c]
    add r3, r0, r3
    ldr r0, _LIT58
    sub r0, r3, r0
    add r0, r6, r0
    lsl r3, r0, #0xf
    lsr r0, r0, #0x11
    orr r3, r0
    add r3, r3, r4
    mvn r6, r1
    add r0, r3, #0x0
    orr r0, r6
    add r6, r4, #0x0
    eor r6, r0
    ldr r0, [sp, #0x38]
    add r6, r0, r6
    ldr r0, _LIT59
    add r0, r6, r0
    add r0, r2, r0
    lsl r2, r0, #0x15
    lsr r0, r0, #0xb
    orr r2, r0
    add r0, r2, r3
    mvn r6, r4
    add r2, r0, #0x0
    orr r2, r6
    add r6, r3, #0x0
    eor r6, r2
    ldr r2, [sp, #0x14]
    add r6, r2, r6
    ldr r2, _LIT60
    sub r2, r6, r2
    add r1, r1, r2
    lsl r2, r1, #0x6
    lsr r1, r1, #0x1a
    orr r2, r1
    add r6, r2, r0
    mvn r2, r3
    add r1, r6, #0x0
    orr r1, r2
    add r2, r0, #0x0
    eor r2, r1
    ldr r1, [sp, #0x30]
    add r2, r1, r2
    ldr r1, _LIT61
    sub r1, r2, r1
    add r1, r4, r1
    lsl r2, r1, #0xa
    lsr r1, r1, #0x16
    orr r2, r1
    add r2, r2, r6
    mvn r4, r0
    add r1, r2, #0x0
    orr r1, r4
    add r4, r6, #0x0
    eor r4, r1
    ldr r1, [sp, #0xc]
    add r4, r1, r4
    ldr r1, _LIT62
    add r1, r4, r1
    add r1, r3, r1
    lsl r3, r1, #0xf
    lsr r1, r1, #0x11
    orr r3, r1
    add r1, r3, r2
    mvn r4, r6
    add r3, r1, #0x0
    orr r3, r4
    add r4, r2, #0x0
    eor r4, r3
    ldr r3, [sp, #0x28]
    add r4, r3, r4
    ldr r3, _LIT63
    sub r3, r4, r3
    add r0, r0, r3
    lsl r3, r0, #0x15
    lsr r0, r0, #0xb
    orr r3, r0
    add r0, r3, r1
    ldr r3, [r5]
    add r3, r3, r6
    str r3, [r5]
    ldr r3, [r5, #0x4]
    add r0, r3, r0
    str r0, [r5, #0x4]
    ldr r0, [r5, #0x8]
    add r0, r0, r1
    str r0, [r5, #0x8]
    ldr r0, [r5, #0xc]
    add r0, r0, r2
    str r0, [r5, #0xc]
    add r0, sp, #0x40
    mov r1, #0x0
    mov r2, #0x40
    bl func_ov004_021df268
    add sp, #0x84
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
_LIT35: .word 0x021ac7f4
_LIT36: .word 0x5b4115bc
_LIT37: .word 0x4bdecfa9
_LIT38: .word 0x0944b4a0
_LIT39: .word 0x41404390
_LIT40: .word 0x289b7ec6
_LIT41: .word 0x155ed806
_LIT42: .word 0x2b10cf7b
_LIT43: .word 0x04881d05
_LIT44: .word 0x262b2fc7
_LIT45: .word 0x1924661b
_LIT46: .word 0x1fa27cf8
_LIT47: .word 0x3b53a99b
_LIT48: .word 0x0bd6ddbc
_LIT49: .word 0x432aff97
_LIT50: .word 0x546bdc59
_LIT51: .word 0x036c5fc7
_LIT52: .word 0x655b59c3
_LIT53: .word 0x70f3336e
_LIT54: .word 0x00100b83
_LIT55: .word 0x7a7ba22f
_LIT56: .word 0x6fa87e4f
_LIT57: .word 0x01d31920
_LIT58: .word 0x5cfebcec
_LIT59: .word 0x4e0811a1
_LIT60: .word 0x08ac817e
_LIT61: .word 0x42c50dcb
_LIT62: .word 0x2ad7d2bb
_LIT63: .word 0x14792c6f
