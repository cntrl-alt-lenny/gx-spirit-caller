        .bss

        .global gSoundLoadState
gSoundLoadState:
        .space 0x2
        .global gSoundLoadState_IsBusy
gSoundLoadState_IsBusy:
        .space 0x6
        .global gSoundArchiveRomOffset
gSoundArchiveRomOffset:
        .space 0xc
