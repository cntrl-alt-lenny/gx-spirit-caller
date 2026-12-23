; Ov020_LoadQuizGraphics — whole-function ship-as-.s (GLOBAL_ASM endgame, brief 302):
; the original disassembly emitted verbatim as a byte-exact mwasm TU.
; For reg-alloc-walled functions with no C match (brief 294 endgame).

        .text
        .extern gOv020_AnimationCounts
        .extern gOv020_Allocator
        .extern gOv020_Quiz
        .extern data_ov020_021ae8d4
        .extern data_ov020_021ae8dc
        .extern data_ov020_021ae8e4
        .extern data_ov020_021ae8ec
        .extern NNS_G2dGetAnimSequenceByIdx
        .extern NNS_G2dSetCellAnimationSpeed
        .extern NNS_G2dInitCellAnimation
        .extern func_0208c79c
        .extern Ov020_LoadCursorBg
        .extern Ov020_LoadUpperBg
        .extern Ov020_LoadAnswerBg0
        .extern Ov020_LoadAnswerBg3
        .extern Ov020_LoadSpriteGraphics
        .extern Ov020_LoadSpriteBanks
        .global Ov020_LoadQuizGraphics
        .arm
Ov020_LoadQuizGraphics:
    stmdb sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, lr}
    mov r0, #0x0
    mov r2, r0
    mov r3, r0
    mov r1, #0x1
    bl Ov020_LoadSpriteGraphics
    mov r2, #0x0
    mov r3, r2
    mov r0, #0x1
    mov r1, #0x2
    bl Ov020_LoadSpriteGraphics
    ldr r5, _LIT0
    ldr r6, _LIT1
    ldr r7, _LIT2
    ldr r8, _LIT3
    mov r4, #0x0
.L_7ec:
    mov r0, r4
    mov r1, r8
    mov r2, r7
    mov r3, r6
    str r5, [sp]
    bl Ov020_LoadSpriteBanks
    add r4, r4, #0x1
    cmp r4, #0x2
    add r5, r5, #0x4
    add r6, r6, #0x4
    add r7, r7, #0x4
    add r8, r8, #0x4
    blt .L_7ec
    ldr r0, _LIT4
    mov sl, #0x0
    add r0, r0, #0x12c
    add fp, r0, #0x800
    mov r5, #0x1000
    mov r4, #0x1
.L_838:
    ldr r0, _LIT5
    mov r7, #0x0
    ldr r9, [r0, sl, lsl #0x2]
    cmp r9, #0x0
    ble .L_898
    ldr r0, _LIT4
    mov r8, fp
    add r6, r0, sl, lsl #0x2
.L_858:
    mov r1, r7, lsl #0x10
    ldr r0, [r6, #0x91c]
    mov r1, r1, lsr #0x10
    bl NNS_G2dGetAnimSequenceByIdx
    mov r1, r0
    mov r0, r8
    ldr r2, [r6, #0x924]
    bl NNS_G2dInitCellAnimation
    mov r0, r8
    mov r1, r5
    bl NNS_G2dSetCellAnimationSpeed
    str r4, [r8, #0x8]
    add r8, r8, #0x54
    add r7, r7, #0x1
    cmp r7, r9
    blt .L_858
.L_898:
    add sl, sl, #0x1
    cmp sl, #0x2
    add fp, fp, #0x54
    blt .L_838
    bl Ov020_LoadCursorBg
    mov r0, #0x4
    bl Ov020_LoadAnswerBg0
    mov r0, #0x4
    bl Ov020_LoadAnswerBg3
    bl Ov020_LoadUpperBg
    ldr r2, _LIT6
    mov r3, #0x1e000
    str r3, [r2, #0x8c0]
    ldr r0, _LIT7
    mvn r1, #0xf
    str r3, [r2, #0x8c4]
    bl func_0208c79c
    ldr r0, _LIT8
    mvn r1, #0xf
    bl func_0208c79c
    mov r0, #0x1
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov020_021ae8ec
_LIT1: .word data_ov020_021ae8e4
_LIT2: .word data_ov020_021ae8dc
_LIT3: .word data_ov020_021ae8d4
_LIT4: .word gOv020_Quiz
_LIT5: .word gOv020_AnimationCounts
_LIT6: .word gOv020_Allocator
_LIT7: .word 0x0400006c
_LIT8: .word 0x0400106c
