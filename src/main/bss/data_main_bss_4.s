; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 19 .bss symbols, range 0x0219b2ac..0x0219b36c.
; split from the original single-TU cluster to carve out matched symbols (fragment 4 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-2).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-4).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-7).

        .bss

        .global gWirelessLinkWork
gWirelessLinkWork:
        .space 0x4
        .global gCurrentSendQueue
gCurrentSendQueue:
        .space 0x4
        .global gCurrentPacketQueue
gCurrentPacketQueue:
        .space 0x4
        .global gLinkKind
gLinkKind:
        .space 0x1c
        .global gWifiSession
gWifiSession:
        .space 0x4
        .global gWifiLinkTask
gWifiLinkTask:
        .space 0x4
        .global gWifiExchangeStarted
gWifiExchangeStarted:
        .space 0x4
        .global gSound
gSound:
        .space 0x12
        .global gSound_Flags
gSound_Flags:
        .space 0xa
        .global gSoundWaveArcEntries
gSoundWaveArcEntries:
        .space 0x4
        .global gSound_LoadThreadSleepCallback
gSound_LoadThreadSleepCallback:
        .space 0xc
        .global gSound_LoadIdleCallbackArg
gSound_LoadIdleCallbackArg:
        .space 0x8
        .global gSoundDefs
gSoundDefs:
        .space 0x4
        .global gFileReadDmaChannel
gFileReadDmaChannel:
        .space 0x4
        .global gSoundBankFreeSizesIn32ByteUnits
gSoundBankFreeSizesIn32ByteUnits:
        .space 0xc
        .global gSoundLoaderMutexWanted
gSoundLoaderMutexWanted:
        .space 0x8
        .global data_0219b330
data_0219b330:
        .space 0x14
        .global gSound_MusicEntries
gSound_MusicEntries:
        .space 0x10
        .global data_0219b354
data_0219b354:
        .space 0x18
