; AOSS callbacks, messages and key storage.
        .bss

        .global gOv004_AossMallocFunc
gOv004_AossMallocFunc:
        .space 0x4
        .global gOv004_AossStepFunc
gOv004_AossStepFunc:
        .space 0x4
        .global gOv004_AossDriverMemory
gOv004_AossDriverMemory:
        .space 0x4
        .global gOv004_AossFreeFunc
gOv004_AossFreeFunc:
        .space 0x4
        .global gOv004_AossMessages
gOv004_AossMessages:
        .space 0x10
        .global gOv004_AossMessageQueue
gOv004_AossMessageQueue:
        .space 0x20
        .global gOv004_AossWepKey
gOv004_AossWepKey:
        .space 0x2
        .global gOv004_AossWepKeyBytes
gOv004_AossWepKeyBytes:
        .space 0x6e
