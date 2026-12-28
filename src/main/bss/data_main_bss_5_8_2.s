; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 7 .bss symbols, range 0x021aa130..0x021aa4a0.
; split from the original single-TU cluster to carve out matched symbols (fragment 5 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 8 of 8, cm-bss-convert-2).
; split from the original cluster to carve out matched symbols (fragment 2 of 2, cm-bss-convert-8).

        .bss

        .global gRuntimeSignalMutex
gRuntimeSignalMutex:
        .space 0x30
        .global gStderrBuffer
gStderrBuffer:
        .space 0x100
        .global gStdoutBuffer
gStdoutBuffer:
        .space 0x100
        .global gStdinBuffer
gStdinBuffer:
        .space 0x100
        .global gErrno
gErrno:
        .space 0x4
        .global gSignalHandlers
gSignalHandlers:
        .space 0x1c
        .global gGlobalDestructorChain
gGlobalDestructorChain:
        .space 0x20
