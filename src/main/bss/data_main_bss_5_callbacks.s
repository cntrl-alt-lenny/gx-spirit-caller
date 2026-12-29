        .bss

        .global gDwcFreeFunc
gDwcFreeFunc:
        .space 0x4
        .global gDwcAllocFunc
gDwcAllocFunc:
        .space 0x4
        .global gDwcLink
gDwcLink:
        .space 0x4
        .global gDwcRandomState
gDwcRandomState:
        .space 0x18
        .global gDwcControl
gDwcControl:
        .space 0x4
        .global gDwcLastSocketError
gDwcLastSocketError:
        .space 0x4
