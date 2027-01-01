        .bss

        .global gSharedState
gSharedState:
        .space 0xaf8
        .global gSharedState_KeysBase
gSharedState_KeysBase:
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
        .global gSharedState_NewCardBase
gSharedState_NewCardBase:
        .space 0x100
        .global gSharedState_DepositBase
gSharedState_DepositBase:
        .space 0x70
