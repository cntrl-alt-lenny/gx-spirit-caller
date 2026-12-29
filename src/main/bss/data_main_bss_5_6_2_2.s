        .bss

        .global gTpInitialized
gTpInitialized:
        .space 0x4
        .global gTpWork
gTpWork:
        .space 0x18
        .global gTpCalibration
gTpCalibration:
        .space 0x20
        .global gPmInitialised
gPmInitialised:
        .space 0x4
