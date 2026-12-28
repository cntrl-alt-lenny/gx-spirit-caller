; Cluster A EUR ov002 module (cm-restock-carve-15). Fragment 1 of 2.
; mwasmarm syntax + dsd LCF auto-routing per brief 116/169.
; 125 .bss symbols, range 0x022cd300..0x022d11bc.

        .bss

        .global gOv002_Selection
gOv002_Selection:
        .space 0xa
        .global gOv002_Selection_TributeCopies
gOv002_Selection_TributeCopies:
        .space 0x6
        .global gOv002_Summon_List
gOv002_Summon_List:
        .space 0x8
        .global gOv002_Summon_Phase
gOv002_Summon_Phase:
        .space 0x4
        .global gOv002_DuelRecordCounters
gOv002_DuelRecordCounters:
        .space 0xd4
        .global gOv002_DuelRecordBits
gOv002_DuelRecordBits:
        .space 0x4
        .global gOv002_Battle
gOv002_Battle:
        .space 0x2c
        .global gOv002_BattleSides
gOv002_BattleSides:
        .space 0x4
        .global gOv002_BattleSides_Slot
gOv002_BattleSides_Slot:
        .space 0x4
        .global gOv002_BattleSides_Defending
gOv002_BattleSides_Defending:
        .space 0x4
        .global gOv002_BattleSides_CardCopy
gOv002_BattleSides_CardCopy:
        .space 0x8
        .global gOv002_BattleSides_BaseAttack
gOv002_BattleSides_BaseAttack:
        .space 0x4
        .global gOv002_BattleStats_BaseDefense
gOv002_BattleStats_BaseDefense:
        .space 0x4
        .global gOv002_BattleStats_Attack
gOv002_BattleStats_Attack:
        .space 0x4
        .global gOv002_BattleStats_Defense
gOv002_BattleStats_Defense:
        .space 0x4
        .global gOv002_BattleSides_Type
gOv002_BattleSides_Type:
        .space 0x8
        .global gOv002_BattleDestroyed
gOv002_BattleDestroyed:
        .space 0x4
        .global gOv002_BattleSides_SelfDestroy
gOv002_BattleSides_SelfDestroy:
        .space 0x4
        .global data_ov002_022cd454
data_ov002_022cd454:
        .space 0x3c
        .global gOv002_BattleDamage
gOv002_BattleDamage:
        .space 0x4
        .global gOv002_BattleDamage_Source
gOv002_BattleDamage_Source:
        .space 0x4
        .global data_ov002_022cd498
data_ov002_022cd498:
        .space 0x4
        .global data_ov002_022cd49c
data_ov002_022cd49c:
        .space 0x4
        .global gOv002_BattleDamage_TargetSlot
gOv002_BattleDamage_TargetSlot:
        .space 0x18
        .global gOv002_SavedBattleSlots
gOv002_SavedBattleSlots:
        .space 0xa
        .global data_ov002_022cd4c2
data_ov002_022cd4c2:
        .space 0xa
        .global gOv002_SavedTargetSlot
gOv002_SavedTargetSlot:
        .space 0x14
        .global gOv002_AttackSnapshot
gOv002_AttackSnapshot:
        .space 0x8
        .global gOv002_SavedTargetCopies
gOv002_SavedTargetCopies:
        .space 0x14
        .global gOv002_SavedTargetCounts
gOv002_SavedTargetCounts:
        .space 0x28
        .global gOv002_AiState
gOv002_AiState:
        .space 0x14
        .global gOv002_AiState_BattleStats
gOv002_AiState_BattleStats:
        .space 0xc
        .global gOv002_AiCachedFlags
gOv002_AiCachedFlags:
        .space 0x4
        .global gOv002_AiCachedLevels
gOv002_AiCachedLevels:
        .space 0x4
        .global gOv002_AiCachedAttacks
gOv002_AiCachedAttacks:
        .space 0x4
        .global gOv002_AiCachedDefences
gOv002_AiCachedDefences:
        .space 0x1b8
        .global gOv002_AiState_AttackScores
gOv002_AiState_AttackScores:
        .space 0x14
        .global data_ov002_022cd71c
data_ov002_022cd71c:
        .space 0x20
        .global gOv002_DuelInfo
gOv002_DuelInfo:
        .space 0x8
        .global gOv002_PlayerTypes
gOv002_PlayerTypes:
        .space 0xc
        .global gOv002_DuelInfo_StartingDecks
gOv002_DuelInfo_StartingDecks:
        .space 0x8
        .global gOv002_DuelInfo_ExtraDeckCount
gOv002_DuelInfo_ExtraDeckCount:
        .space 0x100
        .global gOv002_DuelInfo_Player1StartingDeck
gOv002_DuelInfo_Player1StartingDeck:
        .space 0x110
        .global gOv002_LinkBuffer
gOv002_LinkBuffer:
        .space 0x2
        .global gOv002_LinkBuffer_Args
gOv002_LinkBuffer_Args:
        .space 0x2
        .global gOv002_LinkBuffer_Payload
gOv002_LinkBuffer_Payload:
        .space 0x2fc
        .global gOv002_LinkState
gOv002_LinkState:
        .space 0x4
        .global gOv002_ReceivedCommand
gOv002_ReceivedCommand:
        .space 0x8
        .global gOv002_LinkHandlerStep
gOv002_LinkHandlerStep:
        .space 0x2
        .global gOv002_LinkAnswerSteps
gOv002_LinkAnswerSteps:
        .space 0x2
        .global gOv002_CardList
gOv002_CardList:
        .space 0x10
        .global gOv002_CardListCards
gOv002_CardListCards:
        .space 0x400
        .global gOv002_CardListAreas
gOv002_CardListAreas:
        .space 0x200
        .global gOv002_Chain
gOv002_Chain:
        .space 0x300
        .global gOv002_ChainLinks
gOv002_ChainLinks:
        .space 0x2
        .global gOv002_Chain_LinkLocations
gOv002_Chain_LinkLocations:
        .space 0x2
        .global gOv002_ChainLinks_CopyFlags
gOv002_ChainLinks_CopyFlags:
        .space 0x194
        .global gOv002_ExtraTargets
gOv002_ExtraTargets:
        .space 0x143
        .global gOv002_Chain_EventsOneBased
gOv002_Chain_EventsOneBased:
        .space 0x1d
        .global data_ov002_022ce880
data_ov002_022ce880:
        .space 0x4
        .global gOv002_Chain_EventDetails
gOv002_Chain_EventDetails:
        .space 0xb8
        .global gOv002_FusionMaterials
gOv002_FusionMaterials:
        .space 0x14
        .global gOv002_CommandQueue
gOv002_CommandQueue:
        .space 0x8
        .global gOv002_CommandQueue_Entries
gOv002_CommandQueue_Entries:
        .space 0x2
        .global gOv002_CommandQueue_Entries_A
gOv002_CommandQueue_Entries_A:
        .space 0x2
        .global data_ov002_022ce95c
data_ov002_022ce95c:
        .space 0x2
        .global gOv002_CommandQueue_ArgC
gOv002_CommandQueue_ArgC:
        .space 0x80a
        .global gOv002_MovingCard
gOv002_MovingCard:
        .space 0x4
        .global gOv002_Duel
gOv002_Duel:
        .space 0x4
        .global gOv002_Duel_NextCopyIndex
gOv002_Duel_NextCopyIndex:
        .space 0x4
        .global gOv002_Duel_LastIndex
gOv002_Duel_LastIndex:
        .space 0x4
        .global gOv002_HandCounts
gOv002_HandCounts:
        .space 0x4
        .global gOv002_Duel_DeckCount
gOv002_Duel_DeckCount:
        .space 0x4
        .global gOv002_Duel_GraveCount
gOv002_Duel_GraveCount:
        .space 0x4
        .global gOv002_Duel_ExtraCount
gOv002_Duel_ExtraCount:
        .space 0x4
        .global gOv002_Duel_RemovedCounts
gOv002_Duel_RemovedCounts:
        .space 0x4
        .global gOv002_Duel_FailedDraw
gOv002_Duel_FailedDraw:
        .space 0x8
        .global data_ov002_022cf194
data_ov002_022cf194:
        .space 0x4
        .global gOv002_Duel_PlayerResult
gOv002_Duel_PlayerResult:
        .space 0x4
        .global gOv002_Duel_Slots
gOv002_Duel_Slots:
        .space 0x4
        .global gOv002_Duel_SlotSerial
gOv002_Duel_SlotSerial:
        .space 0x2
        .global gOv002_Duel_BattlePosition
gOv002_Duel_BattlePosition:
        .space 0x2
        .global gOv002_Duel_SlotActive
gOv002_Duel_SlotActive:
        .space 0x2
        .global gOv002_SlotEffectChains
gOv002_SlotEffectChains:
        .space 0x2
        .global gOv002_Duel_SlotCounter
gOv002_Duel_SlotCounter:
        .space 0x4
        .global gOv002_Duel_SlotFlags
gOv002_Duel_SlotFlags:
        .space 0xc0
        .global gOv002_Duel_FieldZoneFaceUp
gOv002_Duel_FieldZoneFaceUp:
        .space 0x4
        .global gOv002_Duel_FieldZoneCounter
gOv002_Duel_FieldZoneCounter:
        .space 0x4
        .global gOv002_Duel_FieldZoneFlags
gOv002_Duel_FieldZoneFlags:
        .space 0xe
        .global gOv002_Duel_PlayerEffectHead
gOv002_Duel_PlayerEffectHead:
        .space 0x6
        .global gOv002_Duel_PlayerFlags
gOv002_Duel_PlayerFlags:
        .space 0x4
        .global gOv002_Duel_Hand
gOv002_Duel_Hand:
        .space 0x140
        .global gOv002_Duel_Deck
gOv002_Duel_Deck:
        .space 0x140
        .global gOv002_Duel_ExtraDeck
gOv002_Duel_ExtraDeck:
        .space 0x78
        .global gOv002_Duel_Grave
gOv002_Duel_Grave:
        .space 0x1b8
        .global gOv002_Duel_RemovedCards
gOv002_Duel_RemovedCards:
        .space 0x1b8
        .global gOv002_Duel_RemovedValues
gOv002_Duel_RemovedValues:
        .space 0x110
        .global gOv002_Duel_Player1Monsters
gOv002_Duel_Player1Monsters:
        .space 0x68
        .global data_ov002_022cfa6c
data_ov002_022cfa6c:
        .space 0x700
        .global data_ov002_022d016c
data_ov002_022d016c:
        .space 0xe4
        .global gOv002_DuelCardRecords
gOv002_DuelCardRecords:
        .space 0x2
        .global data_ov002_022d0252
data_ov002_022d0252:
        .space 0x2
        .global gOv002_Duel_CardRecordsFrom1
gOv002_Duel_CardRecordsFrom1:
        .space 0x318
        .global data_ov002_022d056c
data_ov002_022d056c:
        .space 0xe4
        .global gOv002_Duel_EffectNodes
gOv002_Duel_EffectNodes:
        .space 0x6
        .global gOv002_Duel_EffectNodes_Next
gOv002_Duel_EffectNodes_Next:
        .space 0x2
        .global data_ov002_022d0658
data_ov002_022d0658:
        .space 0x2
        .global data_ov002_022d065a
data_ov002_022d065a:
        .space 0x80a
        .global gOv002_Duel_Phase
gOv002_Duel_Phase:
        .space 0x8
        .global gOv002_DuelRequestAndReply
gOv002_DuelRequestAndReply:
        .space 0x4
        .global gOv002_Duel_DuelKind
gOv002_Duel_DuelKind:
        .space 0x9c
        .global gOv002_RequestValues
gOv002_RequestValues:
        .space 0x10
        .global gOv002_RequestReplyValues
gOv002_RequestReplyValues:
        .space 0x10
        .global gOv002_DuelScene
gOv002_DuelScene:
        .space 0x10
        .global gOv002_CardDataWork
gOv002_CardDataWork:
        .space 0x3c
        .global gOv002_MonsterPictureWork
gOv002_MonsterPictureWork:
        .space 0x4
        .global gOv002_DuelSpriteOamManager
gOv002_DuelSpriteOamManager:
        .space 0x1c
        .global gOv002_BoardOamManager
gOv002_BoardOamManager:
        .space 0x1c
        .global gOv002_MainBg2Transform
gOv002_MainBg2Transform:
        .space 0x10
        .global gOv002_MainBg3Transform
gOv002_MainBg3Transform:
        .space 0x10
        .global gOv002_SubBg2Transform
gOv002_SubBg2Transform:
        .space 0x6
        .global data_ov002_022d0fda
data_ov002_022d0fda:
        .space 0xa
        .global data_ov002_022d0fe4
data_ov002_022d0fe4:
        .space 0x28
        .global gOv002_CardRotationAffines
gOv002_CardRotationAffines:
        .space 0x8
        .global gOv002_SmallCardCache
gOv002_SmallCardCache:
        .space 0x1a8
