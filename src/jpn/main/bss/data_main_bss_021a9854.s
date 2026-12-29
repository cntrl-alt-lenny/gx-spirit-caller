; .bss from 0x021a9854 to 0x021a9ff0: objects that no C file defines yet.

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
        .global data_021a9860
data_021a9860:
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
