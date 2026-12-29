; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 18 .bss symbols, range 0x02105884..0x02105b70.
; split from the original single-TU cluster to carve out matched symbols (fragment 2 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-2).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-3).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-5).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-8).

        .bss

        .global gSave_ScriptFlags
gSave_ScriptFlags:
        .space 0x80
        .global gSave_SceneStack
gSave_SceneStack:
        .space 0x38
        .global data_0210593c
data_0210593c:
        .space 0x10
        .global data_0210594c
data_0210594c:
        .space 0x3d
        .global gSave_Name
gSave_Name:
        .space 0x15
        .global gSave_Level
gSave_Level:
        .space 0x2
        .global gSave_Experience
gSave_Experience:
        .space 0x4
        .global gSave_WifiLevel
gSave_WifiLevel:
        .space 0x4
        .global gSave_WifiExperience
gSave_WifiExperience:
        .space 0x10
        .global gSave_PlayerTitleBits
gSave_PlayerTitleBits:
        .space 0xe
        .global data_021059c6
data_021059c6:
        .space 0x2
        .global gSave_DuelCounts
gSave_DuelCounts:
        .space 0x4
        .global gSave_SpiritStates
gSave_SpiritStates:
        .space 0x2
        .global data_021059ce
data_021059ce:
        .space 0x2
        .global gSave_SpiritStates_Points
gSave_SpiritStates_Points:
        .space 0x7c
        .global gSave_NamedDeck
gSave_NamedDeck:
        .space 0x1
        .global gSave_DeckName
gSave_DeckName:
        .space 0x1b
        .global gSave_DeckCards
gSave_DeckCards:
        .space 0x108
