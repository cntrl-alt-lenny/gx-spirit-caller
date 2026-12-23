; Ov020_AddSelectionFrame — whole-function ship-as-.s (GLOBAL_ASM endgame, brief 302):
; the original disassembly emitted verbatim as a byte-exact mwasm TU.
; For reg-alloc-walled functions with no C match (brief 294 endgame).

        .text
        .extern gOv020_Allocator
        .extern NNS_G2dGetCellDataByIdx
        .extern Ov020_AddCellSprites
        .global Ov020_AddSelectionFrame
        .arm
Ov020_AddSelectionFrame:
    stmdb sp!, {r3, r4, r5, lr}
    sub sp, sp, #0x10
    mov r3, #0x28
    mul r3, r0, r3
    add r0, r3, #0x1a
    mov r3, r0, lsl #0xc
    mov ip, #0x3000
    ldr r0, _LIT0
    mov r5, r1
    str ip, [sp, #0x8]
    str r3, [sp, #0xc]
    ldr r0, [r0, #0x96c]
    mov r1, #0x9
    mov r4, r2
    bl NNS_G2dGetCellDataByIdx
    mvn ip, #0x0
    mov r2, r0
    str ip, [sp]
    add r3, sp, #0x8
    mov r0, r5
    mov r1, r4
    str ip, [sp, #0x4]
    bl Ov020_AddCellSprites
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, pc}
_LIT0: .word gOv020_Allocator
