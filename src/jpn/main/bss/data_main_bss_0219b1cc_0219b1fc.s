; .bss from 0x0219b200 to 0x0219b264: objects that no C file defines yet.

        .bss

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
        .global gSoundArchiveHeap
gSoundArchiveHeap:
        .space 0x14
