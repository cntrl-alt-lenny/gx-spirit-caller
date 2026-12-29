        .bss

        .global gSoundMutex3
gSoundMutex3:
        .space 0x18
        .global gSoundListener
gSoundListener:
        .space 0x1c
        .global gSoundCategoryVolumes
gSoundCategoryVolumes:
        .space 0xc
        .global gSoundCategoryVolumes_Scale
gSoundCategoryVolumes_Scale:
        .space 0x24
        .global gSoundArchive
gSoundArchive:
        .space 0x90
