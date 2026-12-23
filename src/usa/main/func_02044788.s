; func_02044788 — whole-function ship-as-.s (GLOBAL_ASM endgame, brief 302):
; the original disassembly emitted verbatim as a byte-exact mwasm TU.
; For reg-alloc-walled functions with no C match (brief 294 endgame).

        .text
        .extern data_020bec28
        .extern DWC_BACKUPlCheckAddress
        .extern DWC_BACKUPlCheckIp
        .extern DWC_BACKUPlCheckSsid
        .extern DWCi_BACKUPlConvMaskAddr
        .extern memcmp
        .global func_02044788
        .arm
func_02044788:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    mov r4, r0
    ldrb r0, [r4, #0xe7]
    cmp r0, #0xff
    addeq sp, sp, #0x8
    moveq r0, #0x1
    ldmeqia sp!, {r4, pc}
    cmp r0, #0x2
    addhi sp, sp, #0x8
    movhi r0, #0x0
    ldmhiia sp!, {r4, pc}
    add r0, r4, #0x40
    bl DWC_BACKUPlCheckSsid
    cmp r0, #0x0
    addeq sp, sp, #0x8
    moveq r0, #0x0
    ldmeqia sp!, {r4, pc}
    ldr r1, _LIT0
    add r0, r4, #0xc0
    mov r2, #0x4
    bl memcmp
    cmp r0, #0x0
    beq .L_b0
    add r0, r4, #0xc4
    bl DWC_BACKUPlCheckAddress
    cmp r0, #0x0
    addeq sp, sp, #0x8
    moveq r0, #0x0
    ldmeqia sp!, {r4, pc}
    ldrb r0, [r4, #0xd0]
    cmp r0, #0x20
    addhi sp, sp, #0x8
    movhi r0, #0x0
    ldmhiia sp!, {r4, pc}
    add r1, sp, #0x0
    bl DWCi_BACKUPlConvMaskAddr
    add r1, sp, #0x0
    add r0, r4, #0xc0
    bl DWC_BACKUPlCheckIp
    cmp r0, #0x0
    addeq sp, sp, #0x8
    moveq r0, #0x0
    ldmeqia sp!, {r4, pc}
.L_b0:
    ldr r1, _LIT0
    add r0, r4, #0xc8
    mov r2, #0x4
    bl memcmp
    cmp r0, #0x0
    beq .L_f0
    add r0, r4, #0xc8
    bl DWC_BACKUPlCheckAddress
    cmp r0, #0x0
    bne .L_f0
    add r0, r4, #0xcc
    bl DWC_BACKUPlCheckAddress
    cmp r0, #0x0
    addeq sp, sp, #0x8
    moveq r0, #0x0
    ldmeqia sp!, {r4, pc}
.L_f0:
    mov r0, #0x1
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_020bec28
