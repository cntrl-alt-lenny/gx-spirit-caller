        .bss

        .global gOsSwitchThreadCallback
gOsSwitchThreadCallback:
        .space 0x4
        .global gOsCurrentThreadPtr
gOsCurrentThreadPtr:
        .space 0x4
