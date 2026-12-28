; .bss from 0x0219b470 to 0x0219c3c0: objects that no C file defines yet.

        .bss

        .global gSoundTrackFades
gSoundTrackFades:
        .space 0x210
        .global gSoundEntries
gSoundEntries:
        .space 0x1e0
        .global gSoundEntries_NonMusic
gSoundEntries_NonMusic:
        .space 0xac8
        .global gSoundEntries_Last
gSoundEntries_Last:
        .space 0x78
        .global gSoundLoadState
gSoundLoadState:
        .space 0x2
        .global gSoundLoadState_IsBusy
gSoundLoadState_IsBusy:
        .space 0x6
        .global gSoundArchiveRomOffset
gSoundArchiveRomOffset:
        .space 0xc
        .global gSoundArchiveBlocks
gSoundArchiveBlocks:
        .space 0xc
