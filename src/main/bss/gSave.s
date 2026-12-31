; One Save (game/save.h). Save_ResetData needs the level stores based at +0x9f0.
        .bss

        .global gSave
gSave:
        .space 0x9f0
        .global data_0210593c
data_0210593c:
        .space 0x111c
