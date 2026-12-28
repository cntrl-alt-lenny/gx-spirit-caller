; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 50 .bss symbols, range 0x02105f3c..0x02186a58.
; split from the original single-TU cluster to carve out matched symbols (fragment 2 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-2).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-3).
; split from the original cluster to carve out matched symbols (fragment 2 of 2, cm-bss-convert-5).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-6).

        .bss

        .global data_02105f3c
data_02105f3c:
        .space 0x10
        .global data_02105f4c
data_02105f4c:
        .space 0x55c
        .global gSave_DuelBonusSeenBits
gSave_DuelBonusSeenBits:
        .space 0x10
        .global gSave_Packs
gSave_Packs:
        .space 0x1
        .global data_021064b9
data_021064b9:
        .space 0x13
        .global gSave_PackFirstDay
gSave_PackFirstDay:
        .space 0x4
        .global gSave_PackPercent
gSave_PackPercent:
        .space 0x1
        .global data_021064d1
data_021064d1:
        .space 0x26b
        .global data_0210673c
data_0210673c:
        .space 0x10
        .global data_0210674c
data_0210674c:
        .space 0x5e
        .global gSave_PasswordPointsSpent
gSave_PasswordPointsSpent:
        .space 0x2
        .global gSave_PasswordCardsBought
gSave_PasswordCardsBought:
        .space 0x8
        .global data_021067b4
data_021067b4:
        .space 0x20
        .global gSave_TutorialRead
gSave_TutorialRead:
        .space 0x20
        .global gSave_PuzzlesShown
gSave_PuzzlesShown:
        .space 0x8
        .global gSave_PuzzlesPlayed
gSave_PuzzlesPlayed:
        .space 0x8
        .global gSave_PuzzlesSolved
gSave_PuzzlesSolved:
        .space 0x8
        .global gSave_TutorialCompleteBits
gSave_TutorialCompleteBits:
        .space 0x2
        .global gSave_PuzzleCompletionFlags
gSave_PuzzleCompletionFlags:
        .space 0x2
        .global gSave_Mail
gSave_Mail:
        .space 0x12c
        .global data_0210693c
data_0210693c:
        .space 0x10
        .global data_0210694c
data_0210694c:
        .space 0xa8
        .global gSave_OpenMail
gSave_OpenMail:
        .space 0x58
        .global data_02106a4c
data_02106a4c:
        .space 0xc
        .global gSoundWorkMemory
gSoundWorkMemory:
        .space 0xae9f
        .global data_021118f7
data_021118f7:
        .space 0x10002
        .global data_021218f9
data_021218f9:
        .space 0x270a
        .global data_02124003
data_02124003:
        .space 0x8
        .global data_0212400b
data_0212400b:
        .space 0xe
        .global data_02124019
data_02124019:
        .space 0xc3ef
        .global data_02130408
data_02130408:
        .space 0x14f2
        .global data_021318fa
data_021318fa:
        .space 0x5f90
        .global data_0213788a
data_0213788a:
        .space 0x200
        .global data_02137a8a
data_02137a8a:
        .space 0x100
        .global data_02137b8a
data_02137b8a:
        .space 0x9d71
        .global data_021418fb
data_021418fb:
        .space 0x609f
        .global data_0214799a
data_0214799a:
        .space 0x200
        .global data_02147b9a
data_02147b9a:
        .space 0x200
        .global data_02147d9a
data_02147d9a:
        .space 0x200
        .global data_02147f9a
data_02147f9a:
        .space 0x8268
        .global data_02150202
data_02150202:
        .space 0xddb
        .global data_02150fdd
data_02150fdd:
        .space 0x525
        .global data_02151502
data_02151502:
        .space 0x3fa
        .global data_021518fc
data_021518fc:
        .space 0xd727
        .global data_0215f023
data_0215f023:
        .space 0x11f2
        .global data_02160215
data_02160215:
        .space 0x16e8
        .global data_021618fd
data_021618fd:
        .space 0xe917
        .global data_02170214
data_02170214:
        .space 0x16f1
        .global data_02171905
data_02171905:
        .space 0x10001
        .global data_02181906
data_02181906:
        .space 0x5152
