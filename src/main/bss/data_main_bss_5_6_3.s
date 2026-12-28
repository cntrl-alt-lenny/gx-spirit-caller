; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 56 .bss symbols, range 0x021a5d30..0x021a66c8.
; split from the original single-TU cluster to carve out matched symbols (fragment 5 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 6 of 8, cm-bss-convert-2).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-5).
; split from the original cluster to carve out matched symbols (fragment 2 of 3, cm-bss-convert-7).
; split from the original cluster to carve out matched symbols (fragment 1 of 3, cm-bss-convert-9).

        .bss

        .global gSndStreamCommandList
gSndStreamCommandList:
        .space 0xc
        .global gSndArcStrmPlayers
gSndArcStrmPlayers:
        .space 0x5c0
        .global gGxVramLockId
gGxVramLockId:
        .space 0x4
        .global gGxDisplayMode
gGxDisplayMode:
        .space 0x4
        .global gVramBankState
gVramBankState:
        .space 0x2
        .global gVramBankState_Bg
gVramBankState_Bg:
        .space 0x2
        .global gGxVramObjBank
gGxVramObjBank:
        .space 0x2
        .global gGxArm7VramBanks
gGxArm7VramBanks:
        .space 0x2
        .global gVramBankState_Texture
gVramBankState_Texture:
        .space 0x2
        .global gVramBankState_TexturePltt
gVramBankState_TexturePltt:
        .space 0x2
        .global gVramBankState_ClearImage
gVramBankState_ClearImage:
        .space 0x2
        .global gVramBankState_BgExtPltt
gVramBankState_BgExtPltt:
        .space 0x2
        .global gVramBankState_ObjExtPltt
gVramBankState_ObjExtPltt:
        .space 0x2
        .global gVramBankState_SubBg
gVramBankState_SubBg:
        .space 0x2
        .global gGxVramSubObjBank
gGxVramSubObjBank:
        .space 0x2
        .global gGxVramSubBgExtPlttBank
gGxVramSubBgExtPlttBank:
        .space 0x2
        .global gVramBankState_SubObjExtPltt
gVramBankState_SubObjExtPltt:
        .space 0x4
        .global gGxSubBgExtPlttSavedBank
gGxSubBgExtPlttSavedBank:
        .space 0x4
        .global gObjExtPlttAddress
gObjExtPlttAddress:
        .space 0x4
        .global gGxObjExtPlttBank
gGxObjExtPlttBank:
        .space 0x4
        .global gGxBgExtPlttStartOffset
gGxBgExtPlttStartOffset:
        .space 0x4
        .global gGxBgExtPlttLoadAddress
gGxBgExtPlttLoadAddress:
        .space 0x4
        .global gGX_LoadBgExtPlttBank
gGX_LoadBgExtPlttBank:
        .space 0x4
        .global gGxSubObjExtPlttLoadBank
gGxSubObjExtPlttLoadBank:
        .space 0x4
        .global gGxLoadTexFirstAddr
gGxLoadTexFirstAddr:
        .space 0x4
        .global gGxTexPlttLoadAddress
gGxTexPlttLoadAddress:
        .space 0x4
        .global gGxTexPlttLoadBank
gGxTexPlttLoadBank:
        .space 0x4
        .global gGxLoadTexBanks
gGxLoadTexBanks:
        .space 0x4
        .global gGxLoadTexSecondAddress
gGxLoadTexSecondAddress:
        .space 0x4
        .global gGxTexFirstBlockSize
gGxTexFirstBlockSize:
        .space 0x4
        .global gOsiDmaTimerCallbacks
gOsiDmaTimerCallbacks:
        .space 0x4
        .global gOsiDmaTimerCallbacks_Enabled
gOsiDmaTimerCallbacks_Enabled:
        .space 0x4
        .global data_021a635c
data_021a635c:
        .space 0x28
        .global data_021a6384
data_021a6384:
        .space 0x4
        .global gOsiDmaTimerCallbacks_TimerEnabled
gOsiDmaTimerCallbacks_TimerEnabled:
        .space 0x4
        .global gOsiDmaTimerCallbacks_TimerArg
gOsiDmaTimerCallbacks_TimerArg:
        .space 0x28
        .global gOsLocksInitDone
gOsLocksInitDone:
        .space 0x4
        .global gOsExitThreadStack
gOsExitThreadStack:
        .space 0x4
        .global gOsSchedulerLockCount
gOsSchedulerLockCount:
        .space 0x4
        .global gOsLastThreadId
gOsLastThreadId:
        .space 0x4
        .global gOsSwitchThreadCallback
gOsSwitchThreadCallback:
        .space 0x4
        .global gOsCurrentThreadPtr
gOsCurrentThreadPtr:
        .space 0x4
        .global gOsThreadAvailable
gOsThreadAvailable:
        .space 0x4
        .global gOsThreadInfo
gOsThreadInfo:
        .space 0x4
        .global gOsThreadInfo_CurrentThread
gOsThreadInfo_CurrentThread:
        .space 0xc
        .global gOsIdleThread
gOsIdleThread:
        .space 0xc0
        .global gOsMainThread
gOsMainThread:
        .space 0x188
        .global gOsArenaInitialized
gOsArenaInitialized:
        .space 0x4
        .global gOsExtendedArenaEnabled
gOsExtendedArenaEnabled:
        .space 0x4
        .global gOsiExceptionUserHandler
gOsiExceptionUserHandler:
        .space 0x4
        .global gOsiExceptionUserHandlerArg
gOsiExceptionUserHandlerArg:
        .space 0x4
        .global gOsPreviousExceptionHandler
gOsPreviousExceptionHandler:
        .space 0x4
        .global gOsiExceptionContext
gOsiExceptionContext:
        .space 0x80
        .global gOsReservedTimers
gOsReservedTimers:
        .space 0x4
        .global gOSi_IsTickInitialised
gOSi_IsTickInitialised:
        .space 0x4
        .global gOsTickResetPending
gOsTickResetPending:
        .space 0x4
