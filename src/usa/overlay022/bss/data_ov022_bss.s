; Cluster A cross-region apply (brief 169) — usa ov022 module.
; mwasmarm syntax + dsd LCF auto-routing per brief 116.
; 16 .bss symbols.

        .bss

        .global gOv022_Allocator
gOv022_Allocator:
        .space 0x10
        .global gOv022_PaletteProxy
gOv022_PaletteProxy:
        .space 0x14
        .global gOv022_ImageProxy
gOv022_ImageProxy:
        .space 0x24
        .global gOv022_GameOver
gOv022_GameOver:
        .space 0x10
        .global gOv022_UpperSprites
gOv022_UpperSprites:
        .space 0x41c
        .global gOv022_LowerSprites
gOv022_LowerSprites:
        .space 0x41c
        .global gOv022_UnusedControl
gOv022_UnusedControl:
        .space 0x34
        .global gOv022_AnimationBank
gOv022_AnimationBank:
        .space 0x4
        .global gOv022_CellBank
gOv022_CellBank:
        .space 0x4
        .global gOv022_UpperColours
gOv022_UpperColours:
        .space 0x200
        .global gOv022_LowerColours
gOv022_LowerColours:
        .space 0x200
        .global gOv022_ShownUpperColours
gOv022_ShownUpperColours:
        .space 0x168
        .global data_ov022_021ac7f4
data_ov022_021ac7f4:
        .space 0x98
        .global gOv022_ShownLowerColours
gOv022_ShownLowerColours:
        .space 0x134
        .global gOv022_GameOver_ColoursChangedBase
gOv022_GameOver_ColoursChangedBase:
        .space 0x168
        .global gOv022_LetterColours
gOv022_LetterColours:
        .space 0x38
