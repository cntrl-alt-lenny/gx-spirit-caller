; Cluster B size-1/2 bundle — brief 153 workaround #3 (.s variant).
; Cross-region apply via brief 181.
;
; Anchor:  gOv002_DuelEffectAreaPositions
; Range:   0x022ccb68..0x022ccb6c (4 bytes)
; Encloses 1 placeholder(s).
; Per brief 152 workaround #3: bundle preserves each absorbed
; placeholder as a .global label so load relocs resolve.

        .section .data

        .global gOv002_DuelEffectAreaPositions
gOv002_DuelEffectAreaPositions:
        .byte 0x70, 0xff

        .global gOv002_EffectAreaPosition_Y
gOv002_EffectAreaPosition_Y:
        .byte 0x00, 0x00
