; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 28 .bss symbols, range 0x02102d44..0x02104f1c.
; split from the original single-TU cluster to carve out matched symbols (fragment 1 of 5, cm-bss-convert-1).

        .bss

        .global gOwnGlyphSheets16
gOwnGlyphSheets16:
        .space 0x8
        .global gTextSettings_Glyphs
gTextSettings_Glyphs:
        .space 0xd94
        .global data_02103ae0
data_02103ae0:
        .space 0x18
        .global data_02103af8
data_02103af8:
        .space 0x254
        .global gTextCachedGlyphSizes
gTextCachedGlyphSizes:
        .space 0x20
        .global gSpriteQueues
gSpriteQueues:
        .space 0x8
        .global gTouchState
gTouchState:
        .space 0x2c
        .global gManualSort
gManualSort:
        .space 0x4
        .global gMainThread
gMainThread:
        .space 0x4
        .global gG3dCommandBuffer
gG3dCommandBuffer:
        .space 0x25b
        .global data_02104003
data_02104003:
        .space 0xa9
        .global gSharedState
gSharedState:
        .space 0xaf8
        .global data_02104ba4
data_02104ba4:
        .space 0x8
        .global gKeys
gKeys:
        .space 0x94
        .global gSharedState_DuelWinsInMatch
gSharedState_DuelWinsInMatch:
        .space 0x28
        .global gSharedState_DuelistIds
gSharedState_DuelistIds:
        .space 0x8
        .global gSharedState_DeckIndices
gSharedState_DeckIndices:
        .space 0x8
        .global gSharedState_NameLanguages
gSharedState_NameLanguages:
        .space 0x2
        .global gSharedState_PlayerNames
gSharedState_PlayerNames:
        .space 0x1a
        .global gSharedState_Player1Name
gSharedState_Player1Name:
        .space 0x1a
        .global gSharedState_DeckLanguages
gSharedState_DeckLanguages:
        .space 0x2
        .global gSharedState_DeckNames
gSharedState_DeckNames:
        .space 0x34
        .global gSharedState_DuelInfo
gSharedState_DuelInfo:
        .space 0x8
        .global gDuelPlayerControls
gDuelPlayerControls:
        .space 0xc
        .global gDuelDecks
gDuelDecks:
        .space 0xb4
        .global data_02104dac
data_02104dac:
        .space 0x100
        .global data_02104eac
data_02104eac:
        .space 0x70
