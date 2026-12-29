; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 17 .bss symbols, range 0x021a9934..0x021aa0d0.
; split from the original single-TU cluster to carve out matched symbols (fragment 5 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 8 of 8, cm-bss-convert-2).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-8).

        .bss

        .global gCtrdgEnabled
gCtrdgEnabled:
        .space 0x4
        .global gCtrdgInitState
gCtrdgInitState:
        .space 0x4
        .global gCtrdgSharedInfoInitDone
gCtrdgSharedInfoInitDone:
        .space 0x4
        .global data_021a9940
data_021a9940:
        .space 0x4
        .global gCtrdgInitialized
gCtrdgInitialized:
        .space 0x4
        .global gCtrdgPulledOut
gCtrdgPulledOut:
        .space 0x4
        .global gCtrdgPulledOutCallback
gCtrdgPulledOutCallback:
        .space 0x14
        .global gCtrdgHeaderBuffer
gCtrdgHeaderBuffer:
        .space 0x4
        .global gCartridgeHeader_Logo
gCartridgeHeader_Logo:
        .space 0xbc
        .global gCtrdgTaskThreadMemory
gCtrdgTaskThreadMemory:
        .space 0xe8
        .global gCtrdgTaskThread
gCtrdgTaskThread:
        .space 0x4
        .global gCtrdgTaskInfo
gCtrdgTaskInfo:
        .space 0x424
        .global gExitState
gExitState:
        .space 0x10
        .global gExitFunctions
gExitFunctions:
        .space 0x100
        .global gRuntimeLockOwners
gRuntimeLockOwners:
        .space 0x24
        .global gCriticalRegionNestCounts
gCriticalRegionNestCounts:
        .space 0x24
        .global gRuntimeExitMutex
gRuntimeExitMutex:
        .space 0x48
