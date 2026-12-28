; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 34 .bss symbols, range 0x021a1a18..0x021a520c.
; split from the original single-TU cluster to carve out matched symbols (fragment 5 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 5 of 8, cm-bss-convert-2).
; split from the original cluster to carve out matched symbols (fragment 2 of 2, cm-bss-convert-6).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-8).

        .bss

        .global gNNS_G3dGlb_InvSrtCameraMtx
gNNS_G3dGlb_InvSrtCameraMtx:
        .space 0x104
        .global gG3dRenderState
gG3dRenderState:
        .space 0x4
        .global gG3dMaterialResults
gG3dMaterialResults:
        .space 0xe00
        .global gG3dJointScaleCache
gG3dJointScaleCache:
        .space 0x4
        .global gG3dJointScaleCache_ScaleY
gG3dJointScaleCache_ScaleY:
        .space 0x4
        .global data_021a2928
data_021a2928:
        .space 0x4
        .global gG3dJointScaleCache_InverseX
gG3dJointScaleCache_InverseX:
        .space 0x4
        .global gG3dJointScaleCache_InverseY
gG3dJointScaleCache_InverseY:
        .space 0x4
        .global gG3dJointScaleCache_InverseZ
gG3dJointScaleCache_InverseZ:
        .space 0x5ec
        .global gG3dNodeMixMtxCache
gG3dNodeMixMtxCache:
        .space 0x40
        .global gG3dNodeMixCache_Normal
gG3dNodeMixCache_Normal:
        .space 0x18c0
        .global gG3dGeBuffer
gG3dGeBuffer:
        .space 0x4
        .global gNNS_G3dGeIsSendingDL
gNNS_G3dGeIsSendingDL:
        .space 0x4
        .global gNNS_G3dGeSendDLFast
gNNS_G3dGeSendDLFast:
        .space 0x4
        .global data_021a482c
data_021a482c:
        .space 0x4
        .global data_021a4830
data_021a4830:
        .space 0x4
        .global gSndInitialized
gSndInitialized:
        .space 0x4
        .global gSndBeginSleepCallback
gSndBeginSleepCallback:
        .space 0xc
        .global gSndWakeCallbackInfo
gSndWakeCallbackInfo:
        .space 0xc
        .global gSndLockedCaptureMask
gSndLockedCaptureMask:
        .space 0x4
        .global gSndAlarmUseMask
gSndAlarmUseMask:
        .space 0x4
        .global gSndLockedChannels
gSndLockedChannels:
        .space 0x4
        .global gSndFreeSeqPlayers
gSndFreeSeqPlayers:
        .space 0xc
        .global gSndSeqPlayerPriorityList
gSndSeqPlayerPriorityList:
        .space 0xc
        .global gSndSeqPlayers
gSndSeqPlayers:
        .space 0x440
        .global gNNSi_SndPlayers
gNNSi_SndPlayers:
        .space 0x18
        .global gNNSi_SndPlayers_PlayableSeqCount
gNNSi_SndPlayers_PlayableSeqCount:
        .space 0x4
        .global gSndPlayers_AllocatableChannels
gSndPlayers_AllocatableChannels:
        .space 0x464
        .global gSndStrmInitialized
gSndStrmInitialized:
        .space 0x4
        .global gSndStrmList
gSndStrmList:
        .space 0xc
        .global gSndStrmBufferPointers
gSndStrmBufferPointers:
        .space 0x40
        .global gNNS_SndStrmChannels
gNNS_SndStrmChannels:
        .space 0x80
        .global gSndCaptureThreadCreated
gSndCaptureThreadCreated:
        .space 0x4
        .global gSndCaptureMessageIndex
gSndCaptureMessageIndex:
        .space 0x4
