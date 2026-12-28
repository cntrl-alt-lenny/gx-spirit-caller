; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 8 .bss symbols, range 0x0219b550..0x0219c4a0.
; split from the original single-TU cluster to carve out matched symbols (fragment 4 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-2).
; split from the original cluster to carve out matched symbols (fragment 2 of 2, cm-bss-convert-4).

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
