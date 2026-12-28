; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 22 .bss symbols, range 0x021a8d50..0x021a9928.
; split from the original single-TU cluster to carve out matched symbols (fragment 5 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 7 of 8, cm-bss-convert-2).
; split from the original cluster to carve out matched symbols (fragment 2 of 2, cm-bss-convert-8).

        .bss

        .global gWmCommandBufferMessages
gWmCommandBufferMessages:
        .space 0x28
        .global gWmPortEvent
gWmPortEvent:
        .space 0x14
        .global gWmPortEvent_Mac
gWmPortEvent_Mac:
        .space 0x10
        .global gWmPortEvent_Ssid
gWmPortEvent_Ssid:
        .space 0x24
        .global gWmCommandBuffers
gWmCommandBuffers:
        .space 0xa00
        .global gWmGameInfoBuffer
gWmGameInfoBuffer:
        .space 0x80
        .global gMbRequestedGameMask
gMbRequestedGameMask:
        .space 0x4
        .global gMbNextGameInfoId
gMbNextGameInfoId:
        .space 0x4
        .global gMbGameInfoCallbackTiming
gMbGameInfoCallbackTiming:
        .space 0x4
        .global gMbGameInfoSendCallback
gMbGameInfoSendCallback:
        .space 0x4
        .global data_021a9850
data_021a9850:
        .space 0x30
        .global gMbGameInfoBeacon
gMbGameInfoBeacon:
        .space 0x8
        .global gMbBeacon_Checksum
gMbBeacon_Checksum:
        .space 0x6
        .global gMbGameInfoBeacon_FragmentData
gMbGameInfoBeacon_FragmentData:
        .space 0x2
        .global gMbRosterPlayers
gMbRosterPlayers:
        .space 0x60
        .global gMbDmaChannel
gMbDmaChannel:
        .space 0x4
        .global gMbWirelessBuffer
gMbWirelessBuffer:
        .space 0x4
        .global gMbCommWork
gMbCommWork:
        .space 0x4
        .global gMbWork
gMbWork:
        .space 0x4
        .global gMbScanParam
gMbScanParam:
        .space 0x20
        .global gMbTaskWorker
gMbTaskWorker:
        .space 0x4
        .global gMbParentPieceBuffer
gMbParentPieceBuffer:
        .space 0x4
