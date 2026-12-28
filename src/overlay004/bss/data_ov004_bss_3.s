; Cluster A .bss wave 2 — overlay 4 (brief 118).
; mwasmarm syntax + dsd LCF auto-routing.
; 174 .bss symbols, range 0x022923d0..0x02293d00.
; split from the original cluster to carve out matched symbols (fragment 3 of 3, cm-bss-convert-2).

        .bss

        .global gOv004_AossMallocFunc
gOv004_AossMallocFunc:
        .space 0x4
        .global gOv004_AossStepFunc
gOv004_AossStepFunc:
        .space 0x4
        .global gOv004_AossDriverMemory
gOv004_AossDriverMemory:
        .space 0x4
        .global gOv004_AossFreeFunc
gOv004_AossFreeFunc:
        .space 0x4
        .global gOv004_AossMessages
gOv004_AossMessages:
        .space 0x10
        .global gOv004_AossMessageQueue
gOv004_AossMessageQueue:
        .space 0x20
        .global gOv004_AossWepKey
gOv004_AossWepKey:
        .space 0x2
        .global gOv004_AossWepKeyBytes
gOv004_AossWepKeyBytes:
        .space 0x6e
        .global gOv004_AossFoundNetwork
gOv004_AossFoundNetwork:
        .space 0xc0
        .global gOv004_AossWcmWork
gOv004_AossWcmWork:
        .space 0x4
        .global gOv004_AossScanMode
gOv004_AossScanMode:
        .space 0x4
        .global gOv004_AossWcmConfig
gOv004_AossWcmConfig:
        .space 0x4
        .global gOv004_AossJoinMode
gOv004_AossJoinMode:
        .space 0x4
        .global gOv004_AossScanBssid
gOv004_AossScanBssid:
        .space 0x4
        .global gOv004_AossScanName
gOv004_AossScanName:
        .space 0x4
        .global gOv004_AossDriverState
gOv004_AossDriverState:
        .space 0x4
        .global gOv004_AossWcmHandler
gOv004_AossWcmHandler:
        .space 0x4
        .global gOv004_AossJoinDesc
gOv004_AossJoinDesc:
        .space 0x4
        .global gOv004_AossJoinKey
gOv004_AossJoinKey:
        .space 0x4
        .global gOv004_AossScanBssidBuffer
gOv004_AossScanBssidBuffer:
        .space 0x8
        .global gOv004_AossScanNameBuffer
gOv004_AossScanNameBuffer:
        .space 0x20
        .global gOv004_WarpHasName
gOv004_WarpHasName:
        .space 0x4
        .global gOv004_WarpMallocFunc
gOv004_WarpMallocFunc:
        .space 0x4
        .global gOv004_WarpWcmConfig
gOv004_WarpWcmConfig:
        .space 0x4
        .global gOv004_WarpFreeFunc
gOv004_WarpFreeFunc:
        .space 0x4
        .global gOv004_WarpStopping
gOv004_WarpStopping:
        .space 0x4
        .global gOv004_WarpSentSize
gOv004_WarpSentSize:
        .space 0x4
        .global gOv004_WarpNetworkIndex
gOv004_WarpNetworkIndex:
        .space 0x4
        .global gOv004_WarpExchangeStep
gOv004_WarpExchangeStep:
        .space 0x4
        .global gOv004_WarpHasJoined
gOv004_WarpHasJoined:
        .space 0x4
        .global gOv004_WarpSocketsRunning
gOv004_WarpSocketsRunning:
        .space 0x4
        .global gOv004_WarpJoinKey
gOv004_WarpJoinKey:
        .space 0x4
        .global gOv004_WarpDriverState
gOv004_WarpDriverState:
        .space 0x4
        .global gOv004_WarpStack
gOv004_WarpStack:
        .space 0x4
        .global gOv004_WarpMessageSize
gOv004_WarpMessageSize:
        .space 0x4
        .global gOv004_WarpStep
gOv004_WarpStep:
        .space 0x4
        .global gOv004_WarpWcmWork
gOv004_WarpWcmWork:
        .space 0x4
        .global gOv004_WarpDriverPart
gOv004_WarpDriverPart:
        .space 0x4
        .global gOv004_WarpScanBssid
gOv004_WarpScanBssid:
        .space 0x4
        .global gOv004_WarpScanName
gOv004_WarpScanName:
        .space 0x4
        .global gOv004_WarpJoinDesc
gOv004_WarpJoinDesc:
        .space 0x4
        .global gOv004_WarpWantsMac
gOv004_WarpWantsMac:
        .space 0x4
        .global gOv004_WarpDriverMemory
gOv004_WarpDriverMemory:
        .space 0x4
        .global gOv004_WarpJoinMode
gOv004_WarpJoinMode:
        .space 0x4
        .global gOv004_WarpScans
gOv004_WarpScans:
        .space 0x4
        .global gOv004_WarpScanMode
gOv004_WarpScanMode:
        .space 0x4
        .global gOv004_WarpThreadStarted
gOv004_WarpThreadStarted:
        .space 0x4
        .global gOv004_WarpMessageIn
gOv004_WarpMessageIn:
        .space 0x4
        .global gOv004_WarpMessageNext
gOv004_WarpMessageNext:
        .space 0x4
        .global gOv004_WarpScanLimit
gOv004_WarpScanLimit:
        .space 0x4
        .global gOv004_WarpDriverStarted
gOv004_WarpDriverStarted:
        .space 0x4
        .global gOv004_WarpResult
gOv004_WarpResult:
        .space 0x4
        .global gOv004_WarpReportFunc
gOv004_WarpReportFunc:
        .space 0x4
        .global gOv004_WarpWcmHandler
gOv004_WarpWcmHandler:
        .space 0x4
        .global gOv004_WarpOwnMac
gOv004_WarpOwnMac:
        .space 0x8
        .global gOv004_WarpPeerMac
gOv004_WarpPeerMac:
        .space 0x8
        .global gOv004_WarpScanBssidBuffer
gOv004_WarpScanBssidBuffer:
        .space 0x8
        .global gOv004_WarpMessages
gOv004_WarpMessages:
        .space 0x10
        .global gOv004_WarpFirstKey
gOv004_WarpFirstKey:
        .space 0x10
        .global gOv004_WarpSocketMutex
gOv004_WarpSocketMutex:
        .space 0x18
        .global gOv004_WarpSessionKey
gOv004_WarpSessionKey:
        .space 0x8
        .global gOv004_WarpDigest
gOv004_WarpDigest:
        .space 0x18
        .global gOv004_WarpScanNameBuffer
gOv004_WarpScanNameBuffer:
        .space 0x20
        .global gOv004_WarpPeerName
gOv004_WarpPeerName:
        .space 0x24
        .global gOv004_WarpThread
gOv004_WarpThread:
        .space 0xc0
        .global gOv004_WarpSettings
gOv004_WarpSettings:
        .space 0x28
        .global data_ov004_022927b0
data_ov004_022927b0:
        .space 0x80
        .global data_ov004_02292830
data_ov004_02292830:
        .space 0x40
        .global gOv004_WarpReceived
gOv004_WarpReceived:
        .space 0x100
        .global data_ov004_02292970
data_ov004_02292970:
        .space 0x64
        .global gOv004_WarpReceived_FirstWepKeyBytes
gOv004_WarpReceived_FirstWepKeyBytes:
        .space 0x98
        .global gOv004_WarpReceived_WpaKey
gOv004_WarpReceived_WpaKey:
        .space 0x58
        .global gOv004_WarpMessage
gOv004_WarpMessage:
        .space 0x8
        .global gOv004_WarpMessageItems
gOv004_WarpMessageItems:
        .space 0x7f8
        .global gOv004_WarpPacket
gOv004_WarpPacket:
        .space 0x800
        .global gOv004_WaitIcon
gOv004_WaitIcon:
        .space 0x4
        .global gOv004_ButtonBar
gOv004_ButtonBar:
        .space 0x4
        .global gOv004_TopMessageOpen
gOv004_TopMessageOpen:
        .space 0x4
        .global gOv004_LanguagePath
gOv004_LanguagePath:
        .space 0x40
        .global gOv004_Cursor
gOv004_Cursor:
        .space 0x4
        .global gOv004_Title
gOv004_Title:
        .space 0x4
        .global gOv004_SignalIcon
gOv004_SignalIcon:
        .space 0x4
        .global gOv004_Keyboard
gOv004_Keyboard:
        .space 0x4
        .global gOv004_NumberPad
gOv004_NumberPad:
        .space 0x4
        .global gOv004_AossDone
gOv004_AossDone:
        .space 0x4
        .global gOv004_Aoss
gOv004_Aoss:
        .space 0x4
        .global gOv004_Language
gOv004_Language:
        .space 0x4
        .global gOv004_ProgramEnded
gOv004_ProgramEnded:
        .space 0x4
        .global gOv004_HeapMemory
gOv004_HeapMemory:
        .space 0x4
        .global gOv004_Options
gOv004_Options:
        .space 0x4
        .global gOv004_Screen
gOv004_Screen:
        .space 0x4
        .global gOv004_ScreenArgs
gOv004_ScreenArgs:
        .space 0x10
        .global gOv004_MessageFiles
gOv004_MessageFiles:
        .space 0x4
        .global gOv004_SettingsMove
gOv004_SettingsMove:
        .space 0x4
        .global gOv004_WarpStatus
gOv004_WarpStatus:
        .space 0x4
        .global gOv004_Messages
gOv004_Messages:
        .space 0x4
        .global gOv004_TopMenuChoice
gOv004_TopMenuChoice:
        .space 0x4
        .global gOv004_TopMenuLitPalettes
gOv004_TopMenuLitPalettes:
        .space 0x4
        .global gOv004_EraseQuestionAnswer
gOv004_EraseQuestionAnswer:
        .space 0x4
        .global gOv004_OptionsMenuChoice
gOv004_OptionsMenuChoice:
        .space 0x4
        .global gOv004_OptionsMenuChosen
gOv004_OptionsMenuChosen:
        .space 0x4
        .global gOv004_OptionsMenuLitPalettes
gOv004_OptionsMenuLitPalettes:
        .space 0x4
        .global gOv004_OptionsMenuPicture
gOv004_OptionsMenuPicture:
        .space 0x4
        .global gOv004_MoveSendingResult
gOv004_MoveSendingResult:
        .space 0x4
        .global gOv004_MoveWarningAnswer
gOv004_MoveWarningAnswer:
        .space 0x4
        .global gOv004_MoveRefusedFrames
gOv004_MoveRefusedFrames:
        .space 0x4
        .global gOv004_MoveFailedNewTopMessage
gOv004_MoveFailedNewTopMessage:
        .space 0x4
        .global gOv004_MoveFailedAnswer
gOv004_MoveFailedAnswer:
        .space 0x4
        .global gOv004_MoveQuestionBroken
gOv004_MoveQuestionBroken:
        .space 0x4
        .global gOv004_MoveQuestionAnswer
gOv004_MoveQuestionAnswer:
        .space 0x4
        .global gOv004_MoveWaitResult
gOv004_MoveWaitResult:
        .space 0x4
        .global gOv004_AossFound
gOv004_AossFound:
        .space 0x4
        .global gOv004_AossFinishFrames
gOv004_AossFinishFrames:
        .space 0x4
        .global gOv004_AossSearchTask
gOv004_AossSearchTask:
        .space 0x4
        .global gOv004_AossDoneFrames
gOv004_AossDoneFrames:
        .space 0x4
        .global gOv004_AccessPointCursor
gOv004_AccessPointCursor:
        .space 0x4
        .global gOv004_AccessPointScroll
gOv004_AccessPointScroll:
        .space 0x4
        .global gOv004_AccessPoints
gOv004_AccessPoints:
        .space 0x4
        .global gOv004_TextEntry
gOv004_TextEntry:
        .space 0x4
        .global gOv004_AddressEntry
gOv004_AddressEntry:
        .space 0x4
        .global gOv004_TestError
gOv004_TestError:
        .space 0x4
        .global gOv004_SlotSettingsItem
gOv004_SlotSettingsItem:
        .space 0x4
        .global gOv004_SlotSettingsOrigin
gOv004_SlotSettingsOrigin:
        .space 0x4
        .global gOv004_SlotSettingsRow
gOv004_SlotSettingsRow:
        .space 0x4
        .global gOv004_SlotSettingsScroll
gOv004_SlotSettingsScroll:
        .space 0x4
        .global gOv004_SlotSettings
gOv004_SlotSettings:
        .space 0x4
        .global gOv004_WarpStep2Result
gOv004_WarpStep2Result:
        .space 0x4
        .global gOv004_WarpStep3Result
gOv004_WarpStep3Result:
        .space 0x4
        .global gOv004_WarpDoneFrames
gOv004_WarpDoneFrames:
        .space 0x4
        .global gOv004_WarpStep1Result
gOv004_WarpStep1Result:
        .space 0x4
        .global gOv004_AccessPointSearchResult
gOv004_AccessPointSearchResult:
        .space 0x4
        .global gOv004_AccessPointSearchFrames
gOv004_AccessPointSearchFrames:
        .space 0x4
        .global gOv004_ConnectionMenuItem
gOv004_ConnectionMenuItem:
        .space 0x4
        .global gOv004_ConnectionMenu
gOv004_ConnectionMenu:
        .space 0x4
        .global gOv004_SlotMenuLastItem
gOv004_SlotMenuLastItem:
        .space 0x4
        .global gOv004_SlotMenuItem
gOv004_SlotMenuItem:
        .space 0x4
        .global gOv004_SlotMenuChosen
gOv004_SlotMenuChosen:
        .space 0x4
        .global gOv004_SlotMenuLitPalettes
gOv004_SlotMenuLitPalettes:
        .space 0x4
        .global gOv004_TestSucceeded
gOv004_TestSucceeded:
        .space 0x4
        .global gOv004_TestDoneFrames
gOv004_TestDoneFrames:
        .space 0x4
        .global gOv004_UsbDoneFrames
gOv004_UsbDoneFrames:
        .space 0x4
        .global gOv004_UsbInsertAnswer
gOv004_UsbInsertAnswer:
        .space 0x4
        .global gOv004_UsbGrantResult
gOv004_UsbGrantResult:
        .space 0x4
        .global gOv004_Map
gOv004_Map:
        .space 0x4
        .global gOv004_PaletteCopy
gOv004_PaletteCopy:
        .space 0x8
        .global gOv004_ScrollBar
gOv004_ScrollBar:
        .space 0x4
        .global gOv004_NetworkSearch
gOv004_NetworkSearch:
        .space 0x4
        .global gOv004_Settings
gOv004_Settings:
        .space 0x4
        .global gOv004_Sound
gOv004_Sound:
        .space 0x4
        .global gOv004_TopPicture
gOv004_TopPicture:
        .space 0x4
        .global gOv004_StepBar
gOv004_StepBar:
        .space 0x4
        .global gOv004_UsbSearch
gOv004_UsbSearch:
        .space 0x4
        .global gOv004_SetupDialog
gOv004_SetupDialog:
        .space 0x4
        .global gOv004_MbWork
gOv004_MbWork:
        .space 0x4
        .global gOv004_MbBitmaps
gOv004_MbBitmaps:
        .space 0x18
        .global gOv004_WhTrace
gOv004_WhTrace:
        .space 0x4
        .global gOv004_WhWork
gOv004_WhWork:
        .space 0x4
        .global gOv004_MoveWork
gOv004_MoveWork:
        .space 0x4
        .global gOv004_Files
gOv004_Files:
        .space 0x4
        .global gOv004_Sprites
gOv004_Sprites:
        .space 0x4
        .global gOv004_Cells
gOv004_Cells:
        .space 0x8
        .global gOv004_Fades
gOv004_Fades:
        .space 0x4
        .global gOv004_Text
gOv004_Text:
        .space 0x4
        .global gOv004_Heap
gOv004_Heap:
        .space 0x4
        .global gOv004_ScreensOff
gOv004_ScreensOff:
        .space 0x4
        .global gOv004_StylusFrames
gOv004_StylusFrames:
        .space 0x4
        .global gOv004_Input
gOv004_Input:
        .space 0x4
        .global gOv004_KeyFrames
gOv004_KeyFrames:
        .space 0x10
        .global gOv004_OldVBlankHandler
gOv004_OldVBlankHandler:
        .space 0x4
        .global gOv004_OldIrqMask
gOv004_OldIrqMask:
        .space 0x4
        .global gOv004_Oam
gOv004_Oam:
        .space 0x4
        .global gOv004_Tiles
gOv004_Tiles:
        .space 0x4
        .global gOv004_OldVideoBanks
gOv004_OldVideoBanks:
        .space 0x34
        .global gOv004_TaskLists
gOv004_TaskLists:
        .space 0x14
